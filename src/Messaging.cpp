#include "Messaging.h"
#include "CommsManager.h"
#include "SensorProcesses.h"
#include "storage/InMemoryStorage.h"
#include "storage/containers/Alive.h"
#include "util.h"
#include <ESP8266WiFi.h>
#include <LittleFS.h>
#include <cstdio>

namespace Messaging {

constexpr unsigned long STATUS_UPDATE_RATE_MS = 50000;

WiFiEventHandler onConnected;
uint8_t seq = 0;

template <typename T> bool publishReadingBase(T &reading) {
  uint8_t buffer[reading.pbSize()];
  size_t n = reading.serializePb(buffer, seq);

  if (CommsManager::wifiConnected() && CommsManager::mqttConnected() &&
      CommsManager::mqttPublish(
          CommsManager::getTopic(MqttTopicMessageType::NDATA), buffer, n)) {
    seq++;
    return true;
  }
  return false;
}

bool publishReading(HumidityReading &reading) {
  CommsManager::bluetoothSend("{\"device\":\"", CommsManager::getClient(),
                              "\",\"type\":\"", reading.getName(),
                              "\",\"value\":", reading.getHumidityPercentage(),
                              "}\n");

  return publishReadingBase(reading);
}

bool publishReading(TemperatureReading &reading) {
  CommsManager::bluetoothSend("{\"device\":\"", CommsManager::getClient(),
                              "\",\"type\":\"", reading.getName(),
                              "\",\"value\":", reading.getDegrees(), "}\n");

  return publishReadingBase(reading);
}

bool publishReading(LightReading &reading) {
  CommsManager::bluetoothSend("{\"device\":\"", CommsManager::getClient(),
                              "\",\"type\":\"", reading.getName(),
                              "\",\"value\":", reading.getLux(), "}\n");

  return publishReadingBase(reading);
}

bool publishReading(CoverReading &reading) {
  CommsManager::bluetoothSend("{\"device\":\"", CommsManager::getClient(),
                              "\",\"type\":\"", reading.getName(), "\"}\n");

  return publishReadingBase(reading);
}

bool publishReading(ShockReading &reading) {
  CommsManager::bluetoothSend("{\"device\":\"", CommsManager::getClient(),
                              "\",\"type\":\"", reading.getName(), "\"}\n");

  return publishReadingBase(reading);
}

bool publishReading(TippedReading &reading) {
  CommsManager::bluetoothSend("{\"device\":\"", CommsManager::getClient(),
                              "\",\"type\":\"", reading.getName(), "\"}\n");

  return publishReadingBase(reading);
}

bool publishReading(GeospatialReading &reading) {
  CommsManager::bluetoothSend("{\"device\":\"", CommsManager::getClient(),
                              "\",\"type\":\"", reading.getName(),
                              "\",\"latitude\":", reading.getLatitude(),
                              ",\"longitude\":", reading.getLongitude(), "}\n");

  return publishReadingBase(reading);
}

template <typename T> void processReading(T &reading) {
  CommsManager::bluetoothSend("{\"device\":\"", CommsManager::getClient(),
                              "\",\"type\":\"", reading.getName(), "\"}\n");

  if (!publishReading(reading)) {
    InMemoryStorage::store(reading);
  }
}

template <typename T> bool publishStored() {
  T reading;
  do {
    while (InMemoryStorage::load(reading)) {
      if (!publishReading(reading)) {
        InMemoryStorage::store(reading);
        return false;
      }
      yield();
    }
  } while (InMemoryStorage::fill(reading));
  return true;
}

bool sendStatusUpdate() {

  Alive update(time(nullptr));
  uint8_t buffer[update.pbSize()];
  size_t n = update.serializePb(buffer, seq);

  if (CommsManager::wifiConnected() && CommsManager::mqttConnected() &&
      CommsManager::mqttPublish(
          CommsManager::getTopic(MqttTopicMessageType::NDATA), buffer, n)) {
    seq++;
    return true;
  }
  return false;
}

} // namespace Messaging

void Messaging::publishStorage() {
  if (!publishStored<GeospatialReading>() ||
      !publishStored<HumidityReading>() ||
      !publishStored<TemperatureReading>() || !publishStored<LightReading>() ||
      !publishStored<CoverReading>() || !publishStored<ShockReading>() ||
      !publishStored<TippedReading>())
    return;
  Serial.println("Published storaged readings!");
}

void Messaging::init() {

  CommsManager::onMQTTconnected.subscribe(publishStorage);
  SensorProcesses::onReadGPS.subscribe(processReading<GeospatialReading>);
  SensorProcesses::onReadHumidity.subscribe(processReading<HumidityReading>);
  SensorProcesses::onReadLight.subscribe(processReading<LightReading>);
  SensorProcesses::onReadTemperature.subscribe(
      processReading<TemperatureReading>);

  SensorProcesses::onCoverChanged.subscribe(processReading<CoverReading>);
  SensorProcesses::onShock.subscribe(processReading<ShockReading>);
  SensorProcesses::onTipped.subscribe(processReading<TippedReading>);
}

void Messaging::update() {
  if (!CommsManager::timeReady())
    return;

  static unsigned long last = 0;
  if (due(last, STATUS_UPDATE_RATE_MS)) {
    sendStatusUpdate();
  }
}
