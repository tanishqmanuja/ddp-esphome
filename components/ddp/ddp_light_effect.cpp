#ifdef USE_ARDUINO

#include "ddp_light_effect.h"
#include "esphome/core/log.h"
#include "esphome/core/helpers.h"
#include "esphome/components/light/light_state.h"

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

namespace esphome {
namespace ddp {

static const char *const TAG = "ddp_light_effect";

void DDPLightEffect::start() { LightEffect::start(); }

void DDPLightEffect::stop() {
  LightEffect::stop();

  if (udp_) {
    udp_->stop();
    udp_.reset();
  }
}

void DDPLightEffect::apply() {
  // Init UDP lazily
  if (!udp_) {
    udp_ = make_unique<WiFiUDP>();
    if (!udp_->begin(port_)) {
      ESP_LOGW(TAG, "Cannot bind DDPLightEffect to %d.", port_);
      return;
    }
  }

  std::vector<uint8_t> payload;
  while (uint16_t packet_size = udp_->parsePacket()) {
    payload.resize(packet_size);

    if (!udp_->read(&payload[0], payload.size())) {
      continue;
    }

    if (!this->process_frame_(&payload[0], payload.size())) {
      ESP_LOGD(TAG, "Frame: Invalid (size=%zu, first=0x%02X).", payload.size(), payload[0]);
      continue;
    }
  }
}

bool DDPLightEffect::process_frame_(const uint8_t *payload, uint16_t size) {
  // size under 10 means we don't even receive a valid header.
  // size under 13 means we don't have enough for even 1 RGB pixel.
  if (size < 13) {
    ESP_LOGE(TAG, "Invalid DDP packet received, too short (size=%d)", size);
    return false;
  }

  // ignore packet if data offset != [00 00 00 00].  This likely means the device is receiving a DDP packet not meant
  // for it. There may be a better way to handle this header field.  One user was receiving packets with non-zero data
  // offset that were screwing up the light effect (flickering).
  if (payload[4] || payload[5] || payload[6] || payload[7]) {
    ESP_LOGE(TAG, "Ignoring DDP Packet with non-zero data offset.");
    return false;
  }

  // first 10 bytes are the header, so consider them used from the get-go
  // if timecode field is used, takes up an additional 4 bytes of header.
  // this component does not handle the timecode field.  If there is a situation
  // where the timecode field is included and cannot be removed, this may need
  // modified to handle the timecode field.  So far, neither WLED nor xLights
  // follow the header spec in general, and neither sends a timecode field.
  return process_payload_(&payload[10], size - 10);
}

bool DDPLightEffect::process_payload_(const uint8_t *payload, uint16_t size) {
  uint8_t bri = 0;

  for (uint16_t i = 0; i + 2 < size; i += 3) {
    uint8_t r = payload[i];
    uint8_t g = payload[i + 1];
    uint8_t b = payload[i + 2];

    uint8_t v = rgb_to_luminance(r, g, b, luminance_strategy_);
    bri = std::max(bri, v);
  }

  auto call = this->state_->turn_on();
  call.set_brightness_if_supported(bri / 255.0f);
  call.set_transition_length_if_supported(0);
  call.set_publish(false);
  call.set_save(false);
  call.perform();

  return true;
}

}  // namespace ddp
}  // namespace esphome

#endif  // USE_ARDUINO