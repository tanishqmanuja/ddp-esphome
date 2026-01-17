#pragma once

#ifdef USE_ARDUINO

#ifdef USE_ESP32
#include <WiFi.h>
#endif

#ifdef USE_ESP8266
#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#endif

#ifdef USE_BK72XX
#include <WiFiUdp.h>
#endif

#include "esphome/core/component.h"
#include "esphome/components/light/light_state.h"
#include "esphome/components/light/light_effect.h"

class UDP;

namespace esphome {
namespace ddp {

enum MonoLuminanceStrategy {
  MAX,         // max(r, g, b)
  PERCEPTUAL,  // 0.2126 R + 0.7152 G + 0.0722 B
  AVERAGE      // (r + g + b) / 3
};

static inline uint8_t rgb_to_luminance(uint8_t r, uint8_t g, uint8_t b, MonoLuminanceStrategy strategy) {
  switch (strategy) {
    case MonoLuminanceStrategy::MAX:
      return std::max({r, g, b});

    case MonoLuminanceStrategy::AVERAGE:
      return (uint16_t(r) + g + b) / 3;

    case MonoLuminanceStrategy::PERCEPTUAL:
    default:
      return (54 * r + 183 * g + 19 * b) >> 8;
  }
}

class DDPLightEffect : public light::LightEffect {
 public:
  explicit DDPLightEffect(const char *name) : LightEffect(name) {}

  void start() override;
  void stop() override;
  void apply() override;
  void set_port(uint16_t port) { this->port_ = port; }
  void set_luminance_strategy(MonoLuminanceStrategy strategy) { this->luminance_strategy_ = strategy; }

 protected:
  uint16_t port_{4048};
  std::unique_ptr<UDP> udp_;
  MonoLuminanceStrategy luminance_strategy_{MonoLuminanceStrategy::PERCEPTUAL};

  bool process_frame_(const uint8_t *payload, uint16_t size);
  bool process_payload_(const uint8_t *payload, uint16_t size);
};

}  // namespace ddp
}  // namespace esphome

#endif  // USE_ARDUINO