#pragma once

#include "esphome/core/component.h"
#include "esphome/core/log.h"
#include "wasm_export.h"
#include <cstring>
#include <pthread.h>

namespace esphome {
namespace atom_wasm {

class AtomWASMRunner : public Component {
 public:
  void setup() override {
    ESP_LOGI(TAG, "Atom ESPHome WAMR setup starting");

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 32768);

    pthread_t tid;
    if (pthread_create(&tid, &attr, &AtomWASMRunner::run_wasm_thread, this) == 0) {
      pthread_detach(tid);
    } else {
      ESP_LOGE(TAG, "failed to create POSIX thread for WAMR");
    }
    pthread_attr_destroy(&attr);
  }

 protected:
  static constexpr const char *TAG = "atom_wasm";

  static void *run_wasm_thread(void *arg) {
    auto *self = static_cast<AtomWASMRunner *>(arg);
    self->execute_();
    return nullptr;
  }

  void execute_() {
    RuntimeInitArgs init_args;
    std::memset(&init_args, 0, sizeof(init_args));
    init_args.mem_alloc_type = Alloc_With_System_Allocator;

    ESP_LOGI(TAG, "initializing WebAssembly Micro Runtime (WAMR)");
    if (!wasm_runtime_full_init(&init_args)) {
      ESP_LOGE(TAG, "WAMR initialization failed");
      return;
    }

    ESP_LOGI(TAG, "WAMR initialized; firmware is ready to load reactor wasm modules");
  }
};

}  // namespace atom_wasm
}  // namespace esphome
