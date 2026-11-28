#pragma once
#include "../serialization/metrics.pb.h"
#include "Reading.h"

class ShockReading : public Reading {
public:
  explicit ShockReading(unsigned long stamp = 0) : Reading(stamp) {};

  static ShockReading deserialize(const uint8_t *buffer) {
    unsigned long stamp;
    memcpy(&stamp, buffer, sizeof(stamp));

    return ShockReading(stamp);
  }

  static constexpr size_t pbSize() { return triggerReadingPb_size; }

  size_t serializePb(uint8_t *buffer, uint64_t seq) const {
    triggerReadingPb msg = triggerReadingPb_init_zero;
    msg.has_timestamp = true;
    msg.timestamp = getTimeStamp();
    msg.has_seq = true;
    msg.seq = seq;
    msg.has_metric = true;
    msg.metric.has_name = true;
    strlcpy(msg.metric.name, getName(), sizeof(msg.metric.name));
    msg.metric.has_datatype = true;
    msg.metric.datatype = 11;
    msg.metric.has_boolean_value = true;
    msg.metric.boolean_value = true;
    return encodePb(triggerReadingPb_fields, msg, buffer, pbSize());
  }

  static constexpr const char *getName() { return "Shock"; }
};
