#pragma once
#include "../serialization/metrics.pb.h"
#include "Reading.h"

class LightReading : public Reading {
private:
  float lux;

public:
  explicit LightReading(unsigned long stamp, float lux)
      : Reading(stamp), lux(lux) {}

  explicit LightReading() : Reading(0), lux(0.0f) {}

  float getLux() const { return lux; }

  size_t serialize(uint8_t *buffer) const {
    size_t offset = Reading::serialize(buffer);
    memcpy(buffer + offset, &lux, sizeof(lux));
    return offset + sizeof(lux);
  }

  static LightReading deserialize(const uint8_t *buffer) {
    unsigned long stamp;
    memcpy(&stamp, buffer, sizeof(stamp));

    float value;
    memcpy(&value, buffer + Reading::size(), sizeof(value));

    return LightReading(stamp, value);
  }

  static constexpr size_t size() { return Reading::size() + sizeof(float); }

  static constexpr size_t pbSize() { return floatReadingPb_size; }

  size_t serializePb(uint8_t *buffer, uint64_t seq) const {
    floatReadingPb msg = floatReadingPb_init_zero;
    msg.has_timestamp = true;
    msg.timestamp = getTimeStamp();
    msg.has_seq = true;
    msg.seq = seq;
    msg.has_metric = true;
    msg.metric.has_name = true;
    strlcpy(msg.metric.name, getName(), sizeof(msg.metric.name));
    msg.metric.has_datatype = true;
    msg.metric.datatype = 9;
    msg.metric.has_float_value = true;
    msg.metric.float_value = lux;
    return encodePb(floatReadingPb_fields, msg, buffer, pbSize());
  }

  static constexpr const char *getName() { return "Light"; }
};
