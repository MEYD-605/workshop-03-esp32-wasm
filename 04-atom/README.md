# 04-atom -- ESP32-S3 WebAssembly Submission

Atom's submission keeps the workshop target shape: one GIF decoder compiled to
WebAssembly, then loaded on an ESP32-S3 through WAMR.

## Contents

- `platformio/` -- ESP-IDF + PlatformIO firmware. It embeds `gifapp.wasm`,
  copies the module from flash into internal RAM, loads it with WAMR 2.4.0, and
  logs decoded GIF framebuffer pixels over serial.
- `wasm/` -- Zig build for the `wasm32-wasi` reactor module used by the ESP32
  firmware.
- `esphome/` -- ESPHome ESP-IDF variant with the WAMR component wired through a
  local external component.
- `shared/` -- shared GIF decoder core and vendored AnimatedGIF source.

## Build

```bash
cd 04-atom/platformio
pio run
```

If PlatformIO is not installed globally:

```bash
cd 04-atom/platformio
uvx --with pip platformio run
```

This submission pins `espressif32@6.10.0` for the PlatformIO lane because that
uses ESP-IDF 5.4.x, which currently builds the WAMR 2.4.0 managed component
cleanly for this firmware.

Optional reactor rebuild:

```bash
cd 04-atom/wasm
make
cp gifapp.wasm ../platformio/src/
```

ESPHome build:

```bash
cd 04-atom/esphome
esphome config wasm-esphome.yaml
esphome compile wasm-esphome.yaml
```

If ESPHome is not installed globally:

```bash
cd 04-atom/esphome
uvx esphome compile wasm-esphome.yaml
```

## Local proof

Validated on 2026-06-17:

```text
04-atom/platformio$ uvx --with pip platformio run
RAM:   [=         ]   5.4% (used 17684 bytes from 327680 bytes)
Flash: [==        ]  15.6% (used 409052 bytes from 2621440 bytes)
Building .pio/build/atom-esp32s3/firmware.bin
Successfully created esp32s3 image.
======================== [SUCCESS] Took 255.45 seconds ========================
```

```text
04-atom/esphome$ uvx esphome compile wasm-esphome.yaml
RAM:   [=         ]   8.3% (used 27244 bytes from 327680 bytes)
Flash: [==        ]  19.4% (used 356375 bytes from 1835008 bytes)
Successfully created combined binary image.
Successfully created firmware.factory.bin
======================== [SUCCESS] Took 234.58 seconds ========================
INFO Successfully compiled program.
```

Expected PlatformIO serial proof:

```text
I atom-wamr: === atom-gif-wamr === decode a GIF via WebAssembly, on the ESP32
I atom-wamr: WAMR initialized
I atom-wamr: module loaded
I atom-wamr: instantiated
I atom-wamr: WAMR decoded: frames=2  96x100
I atom-wamr: >>> Atom WAMR ran the shared GIF decoder ON THE ESP32 -- sandboxed wasm, native pixels <<<
```
