"""ESPHome external component: wamr_pet.

Runs the Tonk pet's gifapp.wasm inside WebAssembly Micro Runtime on the ESP32-S3.
Pulls WAMR as a managed IDF component and applies the six WAMR fixes via
sdkconfig options (REF_TYPES on, CLASSIC interpreter, LIBC_WASI off). PSRAM for
the wasm linear memory is provided by ESPHome's top-level `psram:` block.
"""
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import esp32

CODEOWNERS = ["@tonk"]
DEPENDENCIES = ["esp32"]

wamr_pet_ns = cg.esphome_ns.namespace("wamr_pet")
WamrPet = wamr_pet_ns.class_("WamrPet", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(WamrPet),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[cv.CONF_ID])
    await cg.register_component(var, config)

    # WebAssembly Micro Runtime — Espressif managed component (esp-idf framework only).
    esp32.add_idf_component(
        name="espressif/wasm-micro-runtime",
        ref="2.4.0",
    )

    # The six WAMR fixes that make our decoder load + run on-chip:
    # our gifapp.wasm has ZERO imports → no WASI (also dodges espidf_file.c POSIX
    # gaps on IDF v6); zig/LLVM emits reference-types encoding → REF_TYPES on;
    # the decoder's large LZW/playFrame functions overflow the FAST interpreter's
    # per-function offset table → use the CLASSIC interpreter.
    esp32.add_idf_sdkconfig_option("CONFIG_WAMR_ENABLE_LIBC_WASI", False)
    esp32.add_idf_sdkconfig_option("CONFIG_WAMR_ENABLE_REF_TYPES", True)
    esp32.add_idf_sdkconfig_option("CONFIG_WAMR_INTERP_CLASSIC", True)
    # Keep WAMR's small runtime structs in internal RAM (cache-safe); the big
    # linear-memory alloc still lands in PSRAM via the SPIRAM malloc threshold.
    esp32.add_idf_sdkconfig_option("CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL", 8192)
    esp32.add_idf_sdkconfig_option("CONFIG_SPIRAM_TRY_ALLOCATE_WHEN_FAILS", True)
