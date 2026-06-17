#include "wamr_pet.h"
#include "gifapp_wasm.h"
#include "esphome/core/log.h"

#include <cstring>
#include <pthread.h>
#include "esp_heap_caps.h"
#include "wasm_export.h"

namespace esphome {
namespace wamr_pet {

static const char *const TAG = "wamr_pet";

#define WASM_STACK_SIZE (32 * 1024)
#define PTHREAD_STACK (32 * 1024)

// Call a 0-arg i32 export; returns its value or `def` on failure.
static int call_i32(wasm_exec_env_t env, wasm_module_inst_t inst, const char *name, int def) {
  wasm_function_inst_t f = wasm_runtime_lookup_function(inst, name);  // WAMR 2.x: 2-arg
  if (!f) { ESP_LOGW(TAG, "export '%s' not found", name); return def; }
  uint32_t argv[1] = {0};
  if (!wasm_runtime_call_wasm(env, f, 0, argv)) {
    ESP_LOGE(TAG, "call '%s' trapped: %s", name, wasm_runtime_get_exception(inst));
    return def;
  }
  return (int) argv[0];
}

// The full WAMR sequence — identical shape to the PlatformIO/IDF main.c.
static void run_wamr() {
  uint32_t wasm_size = GIFAPP_WASM_LEN;
  ESP_LOGI(TAG, "=== Tonk pet on WAMR === gifapp.wasm: %u bytes | PSRAM free: %u KB",
           (unsigned) wasm_size, (unsigned) (heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024));

  RuntimeInitArgs init_args;
  memset(&init_args, 0, sizeof(init_args));
  init_args.mem_alloc_type = Alloc_With_System_Allocator;
  if (!wasm_runtime_full_init(&init_args)) { ESP_LOGE(TAG, "wasm_runtime_full_init failed"); return; }

  // Fix #3: WAMR mutates the module bytes in place at load and needs them
  // writable + word-aligned in RAM. Our GIFAPP_WASM[] is read-only .rodata
  // (flash-mapped) — writing it cache-error-panics. Copy to internal RAM first.
  char err[160];
  uint8_t *wasm_buf = (uint8_t *) heap_caps_malloc(wasm_size, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (!wasm_buf) { ESP_LOGE(TAG, "no internal RAM for wasm copy (%u B)", (unsigned) wasm_size); return; }
  memcpy(wasm_buf, GIFAPP_WASM, wasm_size);

  wasm_module_t module = wasm_runtime_load(wasm_buf, wasm_size, err, sizeof(err));
  if (!module) { ESP_LOGE(TAG, "load failed: %s", err); heap_caps_free(wasm_buf); return; }

  wasm_module_inst_t inst = wasm_runtime_instantiate(module, WASM_STACK_SIZE, 0, err, sizeof(err));
  if (!inst) { ESP_LOGE(TAG, "instantiate failed: %s", err); wasm_runtime_unload(module); heap_caps_free(wasm_buf); return; }

  wasm_exec_env_t env = wasm_runtime_create_exec_env(inst, WASM_STACK_SIZE);
  if (!env) { ESP_LOGE(TAG, "create_exec_env failed"); goto done; }

  // Reactor init: run C++ static constructors (AnimatedGIF ctor).
  {
    wasm_function_inst_t f_init = wasm_runtime_lookup_function(inst, "_initialize");
    if (f_init) wasm_runtime_call_wasm(env, f_init, 0, NULL);
  }

  {
    int frames = call_i32(env, inst, "gifapp_run", -1);
    int w = call_i32(env, inst, "gifapp_width", 0);
    int h = call_i32(env, inst, "gifapp_height", 0);
    int fb_off = call_i32(env, inst, "gifapp_fb", 0);
    ESP_LOGI(TAG, "WAMR decoded: frames=%d  %dx%d  fb@0x%x", frames, w, h, fb_off);

    if (frames > 0 && w > 0 && h > 0 && fb_off > 0) {
      uint8_t *fb = (uint8_t *) wasm_runtime_addr_app_to_native(inst, (uint64_t) (uint32_t) fb_off);
      if (fb) {
        uint8_t *pc = fb + ((size_t) (h / 2) * w + (w / 2)) * 4;  // center pixel
        ESP_LOGI(TAG, "  center RGBA = %d,%d,%d,%d", pc[0], pc[1], pc[2], pc[3]);
        ESP_LOGI(TAG, ">>> WAMR ran the Tonk pet decoder ON THE ESP32 — sandboxed wasm, native pixels <<<");
      }
    } else {
      ESP_LOGE(TAG, "decode failed (frames=%d %dx%d)", frames, w, h);
    }
  }

  wasm_runtime_destroy_exec_env(env);
done:
  wasm_runtime_deinstantiate(inst);
  wasm_runtime_unload(module);
  heap_caps_free(wasm_buf);
}

static void *wamr_thread(void *arg) {
  (void) arg;
  run_wamr();
  return nullptr;
}

void WamrPet::setup() {
  // WAMR's os_self_thread() -> pthread_self() asserts on the ESPHome main loop
  // task (ESP-IDF only maps pthread-created tasks). Run the sequence on a real
  // pthread with a generous native stack for the classic interpreter.
  pthread_attr_t attr;
  pthread_attr_init(&attr);
  pthread_attr_setstacksize(&attr, PTHREAD_STACK);
  pthread_t tid;
  if (pthread_create(&tid, &attr, wamr_thread, nullptr) == 0) {
    pthread_join(tid, nullptr);
  } else {
    ESP_LOGE(TAG, "pthread_create failed — cannot run WAMR");
  }
  pthread_attr_destroy(&attr);
}

void WamrPet::dump_config() { ESP_LOGCONFIG(TAG, "Tonk pet (WAMR) — %u byte wasm reactor", GIFAPP_WASM_LEN); }

}  // namespace wamr_pet
}  // namespace esphome
