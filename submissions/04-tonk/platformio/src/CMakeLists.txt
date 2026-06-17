# Tonk pet host component. gifapp.wasm is embedded as a byte-array header
# (gifapp_wasm.h) included by main.c — portable across PlatformIO + ESPHome and
# free of IDF EMBED_FILES path quirks. main.c copies it to internal RAM before
# WAMR loads it (fix #3 — WAMR mutates the module bytes in place and cannot do
# that on flash-mapped .rodata).
idf_component_register(SRCS "main.c"
                       PRIV_REQUIRES esp_psram)
