#include <Arduino.h>
#include <TFT_eSPI.h>
#include <lvgl.h>

// Display resolution
#define SCREEN_W 320
#define SCREEN_H 240

TFT_eSPI tft = TFT_eSPI();

// LVGL draw buffer
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[SCREEN_W * 10];

// UI elements
static lv_obj_t *pm25_label;
static lv_obj_t *pm25_arc;
static lv_obj_t *fleet_label;
static lv_obj_t *time_label;

// Simulated sensor data (replace with actual WiFi/HTTP fetch)
static float pm25 = 35.0;
static int fleet_active = 5;
static int tick_count = 0;

void disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
  uint32_t w = area->x2 - area->x1 + 1;
  uint32_t h = area->y2 - area->y1 + 1;
  tft.startWrite();
  tft.setAddrWindow(area->x1, area->y1, w, h);
  tft.pushColors((uint16_t *)&color_p->full, w * h, true);
  tft.endWrite();
  lv_disp_flush_ready(disp);
}

void setup_ui() {
  // Root bg
  lv_obj_t *scr = lv_scr_act();
  lv_obj_set_style_bg_color(scr, lv_color_hex(0x0D1117), 0);

  // Header
  lv_obj_t *header = lv_label_create(scr);
  lv_label_set_text(header, LV_SYMBOL_HOME " Vessel Fleet Display");
  lv_obj_set_style_text_color(header, lv_color_hex(0x58A6FF), 0);
  lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 8);

  // PM2.5 arc
  pm25_arc = lv_arc_create(scr);
  lv_obj_set_size(pm25_arc, 130, 130);
  lv_obj_align(pm25_arc, LV_ALIGN_CENTER, 0, -10);
  lv_arc_set_range(pm25_arc, 0, 300);
  lv_arc_set_value(pm25_arc, (int)pm25);
  lv_obj_set_style_arc_color(pm25_arc, lv_color_hex(0x21262D), LV_PART_MAIN);
  lv_obj_set_style_arc_color(pm25_arc, lv_color_hex(0x3FB950), LV_PART_INDICATOR);

  // PM2.5 value label
  pm25_label = lv_label_create(scr);
  lv_label_set_text_fmt(pm25_label, "%.0f\nµg/m³", pm25);
  lv_obj_set_style_text_color(pm25_label, lv_color_hex(0xE6EDF3), 0);
  lv_obj_set_style_text_align(pm25_label, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_align(pm25_label, LV_ALIGN_CENTER, 0, -10);

  // DustBoy label
  lv_obj_t *sensor_label = lv_label_create(scr);
  lv_label_set_text(sensor_label, "PM2.5 (DustBoy CMU)");
  lv_obj_set_style_text_color(sensor_label, lv_color_hex(0x8B949E), 0);
  lv_obj_align(sensor_label, LV_ALIGN_CENTER, 0, 50);

  // Fleet status
  fleet_label = lv_label_create(scr);
  lv_label_set_text_fmt(fleet_label, "Fleet: %d active", fleet_active);
  lv_obj_set_style_text_color(fleet_label, lv_color_hex(0x3FB950), 0);
  lv_obj_align(fleet_label, LV_ALIGN_BOTTOM_MID, 0, -24);

  // Time
  time_label = lv_label_create(scr);
  lv_label_set_text(time_label, "--:--");
  lv_obj_set_style_text_color(time_label, lv_color_hex(0x8B949E), 0);
  lv_obj_align(time_label, LV_ALIGN_BOTTOM_RIGHT, -8, -8);
}

void update_display() {
  // Simulate PM2.5 drift (replace with HTTP fetch from DustBoy API)
  pm25 = 35.0 + 20.0 * sin(tick_count * 0.05);
  if (pm25 < 0) pm25 = 0;

  // Update arc color based on AQI
  lv_color_t arc_color;
  if (pm25 < 25)       arc_color = lv_color_hex(0x3FB950); // Good
  else if (pm25 < 50)  arc_color = lv_color_hex(0xD29922); // Moderate
  else if (pm25 < 100) arc_color = lv_color_hex(0xF85149); // Unhealthy
  else                  arc_color = lv_color_hex(0xA371F7); // Hazardous

  lv_obj_set_style_arc_color(pm25_arc, arc_color, LV_PART_INDICATOR);
  lv_arc_set_value(pm25_arc, (int)pm25);
  lv_label_set_text_fmt(pm25_label, "%.0f\nµg/m³", pm25);
  lv_label_set_text_fmt(fleet_label, "Fleet: %d active", fleet_active);
}

void setup() {
  Serial.begin(115200);

  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  lv_init();
  lv_disp_draw_buf_init(&draw_buf, buf, NULL, SCREEN_W * 10);

  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  disp_drv.hor_res = SCREEN_W;
  disp_drv.ver_res = SCREEN_H;
  disp_drv.flush_cb = disp_flush;
  disp_drv.draw_buf = &draw_buf;
  lv_disp_drv_register(&disp_drv);

  setup_ui();
  Serial.println("[Vessel] Display ready");
}

void loop() {
  lv_timer_handler();
  delay(5);
  tick_count++;
  if (tick_count % 200 == 0) {  // Update every ~1s
    update_display();
  }
}
