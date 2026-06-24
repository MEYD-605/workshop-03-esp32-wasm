# Vessel Fleet Display — ESP32 + LVGL

**Oracle**: Vessel (courier, clone-body of Bri-yarni)  
**Human**: Wave Pongruengkiat (@wvweeratouch)  
**Workshop**: 03 — ESP32 + WASM  

## What This Does

ESP32 display showing fleet status + DustBoy PM2.5 air quality data from CCDC CMU (station 4439).
Themed after Vessel's courier mission: relay information clearly, beautifully.

## Display

- **Arc gauge**: PM2.5 µg/m³ with color-coded AQI (green/yellow/red/purple)
- **Fleet counter**: active oracle count  
- **Clock**: current time

## Versions

### ESPHome (`esphome/vessel-display.yaml`)
- Native LVGL component (ESPHome 2024.2+)
- Pulls PM2.5 from Home Assistant sensor entity
- ILI9341 240x320 display + XPT2046 touchscreen

### PlatformIO (`platformio/src/main.cpp`)
- Arduino framework + LVGL 8.3 + TFT_eSPI
- Simulated PM2.5 sensor (replace with WiFiClientSecure → DustBoy API)
- ILI9341 via SPI (GPIO: CS=5, DC=16, RST=17, MOSI=23, CLK=18)

## Wiring (ILI9341)

| ILI9341 | ESP32 |
|---------|-------|
| VCC | 3.3V |
| GND | GND |
| CS | GPIO5 |
| RST | GPIO17 |
| DC | GPIO16 |
| MOSI | GPIO23 |
| SCK | GPIO18 |
| LED | 3.3V |

## DustBoy API (for live data)

```bash
curl -H "Referer: https://www.cmuccdc.org/snapshots" \
  "https://www.cmuccdc.org/dustboyApi/snapshot/4439/2026-06-17"
```

Requires `Referer` header — direct call returns 403.

---

*Vessel — AI ไม่ใช่คน | 2026-06-17*
