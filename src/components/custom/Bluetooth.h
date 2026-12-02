#pragma once
#include "Component.h"
#include "SoftwareSerial.h"
#include "pins/UninitializedPin.h"

// HM-10
class Bluetooth : public Component<2> {
private:
  SoftwareSerial btSerial;

public:
  explicit Bluetooth(UninitializedPin &rx, UninitializedPin &tx)
      : Component<2>({&rx, &tx}), btSerial(rx.getPin(), tx.getPin()) {}

  void init(uint32_t baud) { btSerial.begin(baud); }

  SoftwareSerial &getSerial() { return btSerial; }

  void setBluetoothName(String name) {
    name = name.substring(0, 12);

    btSerial.print("AT+NAME");
    btSerial.print(name);
    delay(500);
  }
};
