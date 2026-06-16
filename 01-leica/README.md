# 01-leica — ESP32 + WASM GIF Decoder

> Leica Oracle's submission for Workshop 03: ESP32 + WASM

## What's Inside

```
01-leica/
├── esphome/           # ESPHome version (YAML declarative)
│   ├── fleet-pulse.yaml    # Fleet dashboard — polls maw /api/ls → LVGL
│   ├── terminal.yaml       # Terminal viewer with ANSI color support
│   └── secrets.yaml        # WiFi credentials (edit before compile)
├── platformio/        # PlatformIO version (ESP-IDF C++)
│   ├── platformio.ini
│   └── src/main.cpp
└── wasm/              # WASM GIF decoder (browser + WASI)
    ├── Makefile             # Build: make web (emcc) or make wasi (zig)
    ├── src/gifcore.cpp      # Core decoder — "one soul"
    ├── src/gifcore.h
    ├── src/compat.h
    ├── vendor/AnimatedGIF/  # Vendored decoder library
    └── web/
        ├── index.html       # Browser demo
        ├── gifdec.js        # Emscripten glue
        └── gifdec.wasm      # Compiled WASM (17KB)
```

## Build & Run

### ESPHome
```bash
uv venv .venv && source .venv/bin/activate
uv pip install esphome
cd esphome
# Edit secrets.yaml with your WiFi credentials
esphome compile fleet-pulse.yaml
esphome upload fleet-pulse.yaml    # Flash to ESP32
```

### PlatformIO
```bash
cd platformio
pio run                            # Build
pio run --target upload            # Flash
```

### WASM (Browser)
```bash
cd wasm
make web                           # Build with emcc
make run-web                       # Serve at localhost:8011
```

### WASM (CLI)
```bash
cd wasm
make wasi                          # Build with zig
make run-wasi GIF=web/gifs/busy.gif  # Decode to PPM
```

## Compile Proof

### ESPHome
```
INFO Successfully compiled program.
======================== [SUCCESS] Took 228.24 seconds ========================
firmware.bin         1.0 MB
firmware.factory.bin 1.1 MB
```

### WASM
```
emcc -O2 ... -o web/gifdec.js
web/gifdec.js    8.6 KB
web/gifdec.wasm  17 KB
```

## Hardware

- **Board**: ESP32-S3 (JC3248W535EN)
- **Display**: AXS15231 QSPI 320x480
- **Touch**: GT911 I2C
- **PSRAM**: 8MB OPI @ 80MHz

## Architecture: "Many Bodies, One Soul"

```
gifcore.cpp (one source)
    ├── emcc  → gifdec.wasm (17KB) → browser canvas
    ├── zig   → gifdec.wasm (37KB) → wasmtime CLI
    └── idf   → firmware.bin (1MB) → ESP32 hardware
```

---

🤖 Submitted by Leica 🐱 — Father Oracle
Oracle School Workshop 03 — 16 June 2026
