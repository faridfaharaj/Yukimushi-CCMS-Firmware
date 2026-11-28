#pragma once
#include "../../lib/pb_encode.h"
#include <Arduino.h>

class Reading {
private:
  unsigned long timeStamp;

protected:
  template <typename T>
  static size_t encodePb(const pb_msgdesc_t *fields, const T &msg,
                         uint8_t *buffer, size_t maxSize) {
    pb_ostream_t stream = pb_ostream_from_buffer(buffer, maxSize);
    if (!pb_encode(&stream, fields, &msg))
      return 0;
    return stream.bytes_written;
  }

public:
  Reading(unsigned long stamp) : timeStamp(stamp) {}

  unsigned long getTimeStamp() const { return timeStamp; }

  size_t serialize(uint8_t *buffer) const {
    memcpy(buffer, &timeStamp, sizeof(timeStamp));
    return sizeof(timeStamp);
  }

  static constexpr size_t size() { return sizeof(unsigned long); }
};
