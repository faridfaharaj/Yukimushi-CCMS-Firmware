#pragma once
#include "../serialization/metrics.pb.h"
#include "Reading.h"

class HumidityReading : public Reading {
private:
  float humidityPercentage;

public:
  explicit HumidityReading(unsigned long stamp, float humidityPercentage)
      : Reading(stamp), humidityPercentage(humidityPercentage) {}

  explicit HumidityReading() : Reading(0), humidityPercentage(0.0f) {}

  float getHumidityPercentage() const { return humidityPercentage; }

  size_t serialize(uint8_t *buffer) const {
    size_t offset = Reading::serialize(buffer);

    memcpy(buffer + offset, &humidityPercentage, sizeof(humidityPercentage));

    return offset + sizeof(humidityPercentage);
  }

  static HumidityReading deserialize(const uint8_t *buffer) {
    unsigned long stamp;
    memcpy(&stamp, buffer, sizeof(stamp));

    float value;
    memcpy(&value, buffer + Reading::size(), sizeof(value));

    return HumidityReading(stamp, value);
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
    msg.metric.float_value = humidityPercentage;
    return encodePb(floatReadingPb_fields, msg, buffer, pbSize());
  }

  static constexpr const char *getName() { return "Humidity"; }
};
