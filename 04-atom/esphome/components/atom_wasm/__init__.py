import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID

CODEOWNERS = ["@thebuilderofmoebius9"]
DEPENDENCIES = ["esp32"]

atom_wasm_ns = cg.esphome_ns.namespace("atom_wasm")
AtomWASMRunner = atom_wasm_ns.class_("AtomWASMRunner", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(AtomWASMRunner),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
