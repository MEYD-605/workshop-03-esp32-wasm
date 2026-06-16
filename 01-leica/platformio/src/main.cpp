#include <stdio.h>
#include "gifcore.h"

extern "C" void app_main(void) {
    printf("Leica GIF Decoder — ESP32-S3\n");
    printf("gifcore ready: gif_open/gif_play/gif_close\n");
    printf("WASM-compatible decoder running on native ESP-IDF\n");
}
