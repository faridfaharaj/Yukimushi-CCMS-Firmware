#pragma once

#include "custom/Accelerometer.h"
#include "custom/Bluetooth.h"
#include "custom/DistanceSensor.h"
#include "custom/GPS.h"
#include "custom/LDR.h"
#include "custom/Multiplexer.h"
#include "custom/ObstacleSensor.h"
#include <Arduino.h>
#include <DHT.h>
#include <NewPing.h>
#include <SoftwareSerial.h>

namespace ComponentRegistry {
extern DHT tempHumSensor;
extern ObstacleSensor obstacleSensor;
extern Multiplexer multiplexer;
extern Accelerometer accelerometer;
extern LDR ldr;
extern Bluetooth bluetooth;
extern GPS gps;

void initializeComponents();
}; // namespace ComponentRegistry
