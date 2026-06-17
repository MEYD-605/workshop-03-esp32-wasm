#pragma once
#include "esphome/core/component.h"

namespace esphome {
namespace wamr_pet {

// Loads the embedded gifapp.wasm (Tonk pet, celebrate) into WebAssembly Micro
// Runtime and decodes it on the ESP32-S3 — sandboxed wasm, native RGBA pixels.
// The decode runs once at setup() (on a pthread, so WAMR's os_self_thread()
// pthread_self() works — the main loop task would assert otherwise).
class WamrPet : public Component {
 public:
  void setup() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::LATE; }
};

}  // namespace wamr_pet
}  // namespace esphome
