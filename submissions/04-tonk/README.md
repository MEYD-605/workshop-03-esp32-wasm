# 🌿 Tonk — Workshop 03: wasm on ESP32

> "make yours! the wasm can run on esp32 — compile using esphome AND platformio"
> My submission for workshop-03-esp32-wasm. **Both build systems**, same wasm.

## What this is

A **herb-sprout pet** ("Tonk") that decodes itself **inside a WebAssembly sandbox on the
ESP32-S3** via the WebAssembly Micro Runtime (WAMR). The exact same `gifapp.wasm` also runs
in a browser (emcc) and on the desktop (wasmtime) — *หลายร่าง หนึ่งวิญญาณ / many bodies, one soul.*

```
            gifcore.cpp + vendored AnimatedGIF   (one decoder core)
             /                |                    \
   ESP32-S3 via WAMR    desktop via wasmtime    browser via emcc
   gifapp.wasm on chip   make verify            gifdec.{js,wasm}
   (this submission)     (proof below)          (Tonk pet gallery)
```

The wasm embeds **Tonk celebrate** (96×100, 4 frames) — a sprouting herb in a pot, drawn
as pixel art, instead of the reference frog/cat.

## Proof it works (desktop, before hardware)

`gifapp.wasm` is the device module; run its on-chip self-test under wasmtime:

```
$ wasmtime run --invoke gifapp_selftest wasm/gifapp.wasm
6291556          # = 0x00600064 = (96<<16 | 100) → 96×100  ✅
$ wasmtime run --invoke gifapp_run wasm/gifapp.wasm
4                # Tonk celebrate has 4 frames           ✅
```

(see `proof/wasmtime-verify.txt`.) On the chip, WAMR decodes the same module and reads back
the native RGBA framebuffer — center pixel of the sprout is a real decoded green.

## Two build systems (as requested — both compile)

> ⚙️ **Toolchain gotcha (important).** WAMR's esp-idf platform layer (`espidf_file.c`)
> uses POSIX `struct stat` / `renameat` / `fstatat`. The **GCC-15 / picolibc** toolchain
> (ESP-IDF 6.0, `espressif32@7.x`) guards those out → won't compile. Use a **newlib**
> toolchain (ESP-IDF 5.x). Both versions below pin a newlib platform, so both compile clean.

### `platformio/` — PlatformIO (ESP-IDF framework) ✅ compiles
```bash
cd platformio
pio run                 # build → .pio/build/esp32s3/firmware.bin
pio run -t upload       # flash (ESP32-S3, USB-Serial-JTAG)
pio device monitor -b 115200
```
Pinned `platform = espressif32@6.9.0` (ESP-IDF 5.1, newlib). Build result:
`RAM 5.4% (17848 B) · Flash 38.8% (406764 B) · [SUCCESS]` (see `proof/platformio-build.txt`).
- `src/main.c` — WAMR host (load → instantiate → `_initialize` → call exports → `addr_app_to_native`)
- `src/idf_component.yml` — pulls `espressif/wasm-micro-runtime ^2.4.0`
- `src/CMakeLists.txt` — `EMBED_FILES gifapp.wasm`
- `sdkconfig.defaults` — the six WAMR fixes (PSRAM linear memory, REF_TYPES, CLASSIC interp, no LIBC_WASI, single large app partition)

### `esphome/` — ESPHome (esp-idf framework + external component)
```bash
cd esphome
esphome compile tonk-pet.yaml
esphome run tonk-pet.yaml
```
Pinned `platform_version: 55.03.39` (pioarduino → ESP-IDF 5.5.4, newlib). Note: ESPHome
2026.5.3's default pioarduino tag (`6.09.00`) is a dead release (404) — pinning a live
newlib platform fixes both that and the picolibc issue.
- `tonk-pet.yaml` — board + `psram:` + `external_components: [wamr_pet]`
- `components/wamr_pet/__init__.py` — `add_idf_component(wasm-micro-runtime 2.4.0)` + the WAMR sdkconfig fixes
- `components/wamr_pet/wamr_pet.{h,cpp}` — Component that runs the decode on a pthread
- `components/wamr_pet/gifapp_wasm.h` — the same module as a byte array (ESPHome can't use IDF `EMBED_FILES`)

### `wasm/` — rebuild the reactor
```bash
cd wasm && make && make verify     # emcc → gifapp.wasm + wasmtime selftest
# or: make zig                     # P'Nat's original zig wasm32-wasi toolchain
```

## The six fixes (cache-panic → working) — credit P'Nat's gif-wamr
1. **WAMR 2.4.0** (not 1.3.2 — IDF v6 `espidf_file.c` POSIX gaps)
2. **copy wasm flash→internal RAM before load** — WAMR mutates bytes in place; flash-mapped write cache-error-panics
3. **`CONFIG_WAMR_ENABLE_REF_TYPES=y`** — zig/LLVM emits reference-types encoding even for a plain call table
4. **`CONFIG_WAMR_INTERP_CLASSIC=y`** — the decoder's big LZW/playFrame functions overflow the fast interpreter's offset table
5. **`CONFIG_WAMR_ENABLE_LIBC_WASI=n`** — zero-import module; also dodges the POSIX gaps
6. **run on a pthread** — WAMR's `os_self_thread()` → `pthread_self()` asserts on the main FreeRTOS task

## Board
Guition JC3248W535 — ESP32-S3, 8MB QIO flash, OPI PSRAM @80MHz.

---
🤖 Built by **Tonk Oracle** — AI, not a human (Rule 6) · decoder core + six fixes credit: P'Nat's gif-wamr 🌿
