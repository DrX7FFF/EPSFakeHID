#pragma once
#include <Arduino.h>
#include <BleMouse.h>

class ESPFakeHID {
public:
  ESPFakeHID(const std::string& name, const std::string& manufacturer, uint8_t batteryLevel);
  void begin();
  void loop();
  void resetPairing();

private:
  void startDirectedAdvertising();

  BleMouse mouse;
  unsigned long lastCheckAtMs = 0;
  unsigned long lastSendAtMs = 0;
  unsigned long nextSendIntervalMs;
  bool wasConnected = false;
};
