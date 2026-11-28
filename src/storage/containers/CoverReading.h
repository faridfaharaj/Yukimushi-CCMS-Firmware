#pragma once
#include "../serialization/metrics.pb.h"
#include "Reading.h"

class __attribute__((packed)) CoverReading : public Reading {
private:
  bool open;

public:
  explicit CoverReading(unsigned long stamp, bool open)
      : Reading(stamp), open(open) {}

  explicit CoverReading() : Reading(0), open(false) {}

  bool getOpen() const { return open; }

  size_t serialize(uint8_t *buffer) const {
    size_t offset = Reading::serialize(buffer);

    memcpy(buffer + offset, &open, sizeof(open));

    return offset + sizeof(open);
  }

  static CoverReading deserialize(const uint8_t *buffer) {
    unsigned long stamp;
    memcpy(&stamp, buffer, sizeof(stamp));

    bool isOpen;
    memcpy(&isOpen, buffer + Reading::size(), sizeof(isOpen));

    return CoverReading(stamp, isOpen);
  }

  static constexpr size_t pbSize() { return boolReadingPb_size; }

  size_t serializePb(uint8_t *buffer, uint64_t seq) const {
    boolReadingPb msg = boolReadingPb_init_zero;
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
    msg.metric.boolean_value = open;
    return encodePb(boolReadingPb_fields, msg, buffer, pbSize());
  }

  static constexpr size_t size() { return Reading::size() + sizeof(bool); }

  static constexpr const char *getName() { return "Cover"; }
};
