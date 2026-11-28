#pragma once
#include "../serialization/metrics.pb.h"
#include "Reading.h"

class GeospatialReading : public Reading {
private:
  double latitude;
  double longitude;

public:
  explicit GeospatialReading(unsigned long stamp, double latitude,
                             double longitude)
      : Reading(stamp), latitude(latitude), longitude(longitude) {}

  explicit GeospatialReading() : Reading(0), latitude(0.0), longitude(0.0) {}

  double getLatitude() const { return latitude; }
  double getLongitude() const { return longitude; }

  size_t serialize(uint8_t *buffer) const {
    size_t offset = Reading::serialize(buffer);

    memcpy(buffer + offset, &latitude, sizeof(latitude));
    offset += sizeof(latitude);

    memcpy(buffer + offset, &longitude, sizeof(longitude));
    offset += sizeof(longitude);

    return offset;
  }

  static GeospatialReading deserialize(const uint8_t *buffer) {
    unsigned long stamp;
    memcpy(&stamp, buffer, sizeof(stamp));

    double lat;
    memcpy(&lat, buffer + Reading::size(), sizeof(lat));

    double lng;
    memcpy(&lng, buffer + Reading::size() + sizeof(lat), sizeof(lng));

    return GeospatialReading(stamp, lat, lng);
  }

  static constexpr size_t size() {
    return Reading::size() + 2 * sizeof(double);
  }

  static constexpr size_t pbSize() { return geospatialReadingPb_size; }

  size_t serializePb(uint8_t *buffer, uint64_t seq) const {
    geospatialReadingPb msg = geospatialReadingPb_init_zero;
    msg.has_timestamp = true;
    msg.timestamp = getTimeStamp();
    msg.has_seq = true;
    msg.seq = seq;
    msg.has_metric = true;
    msg.metric.has_name = true;
    strlcpy(msg.metric.name, getName(), sizeof(msg.metric.name));
    msg.metric.has_datatype = true;
    msg.metric.datatype = 17;
    msg.metric.has_bytes_value = true;
    msg.metric.bytes_value.size = 16;
    memcpy(msg.metric.bytes_value.bytes, &latitude, 8);
    memcpy(msg.metric.bytes_value.bytes + 8, &longitude, 8);
    return encodePb(geospatialReadingPb_fields, msg, buffer, pbSize());
  }

  static constexpr const char *getName() { return "Geospatial"; }
};
