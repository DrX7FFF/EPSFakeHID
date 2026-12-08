#include <Arduino.h>
#include <ESPFakeHID.h>

constexpr uint8_t kBootButtonPin = 0;
constexpr unsigned long kPairingResetHoldMs = 5000;
ESPFakeHID fakeHID("M240", "Logitech", 100);
volatile unsigned long bootPressedAtMs = 0;
volatile bool pairingResetRequested = false;

void IRAM_ATTR onBootButtonChange() {
  if (digitalRead(kBootButtonPin) == LOW) {
    bootPressedAtMs = millis();
  } else if (bootPressedAtMs != 0) {
    if (millis() - bootPressedAtMs > kPairingResetHoldMs) {
      pairingResetRequested = true;
    }
    bootPressedAtMs = 0;
  }
}

void setup() {
  Serial.begin(115200);
  Serial.print("Started\n");
  pinMode(kBootButtonPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(kBootButtonPin), onBootButtonChange, CHANGE);
  fakeHID.begin();
}

void loop() {
  if (pairingResetRequested) {
    fakeHID.resetPairing();
  }
  fakeHID.loop();
}
