#pragma once
#include "Component.h"
#include "pins/InputPinBase.h"

class ObstacleSensor : public Component<1> {
public:
  explicit ObstacleSensor(InputPinBase &pin) : Component<1>({&pin}) {}

  bool getState() { return getPin(0)->readDigital(); }
};
