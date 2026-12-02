#pragma once
#include "DeviceState.h"
#include "Event.h"
#include "components/ComponentRegistry.h"
#include <ArduinoJson.h>
#include <stdint.h>

namespace CommsManager {

extern Event<1> onMQTTconnected;

void wifiInit(const char *WIFI_SSID, const char *WIFI_PASSWORD);
void mqttInit(const char *server, uint16_t port, const char *org);

void update();
bool wifiConnected();
bool mqttConnected();

bool mqttPublish(const char *topic, const uint8_t *payload, size_t size);

template <typename... Args> void bluetoothSend(Args &&...args) {
  (ComponentRegistry::bluetooth.getSerial().print(std::forward<Args>(args)), ...);

  ComponentRegistry::bluetooth.getSerial().println();
}

bool timeInit();

void ntpInit();

inline bool timeReady() { return time(nullptr) > 1700000000; }

const char *getTopic(MqttTopicMessageType type);

const char *getClient();

} // namespace CommsManager
