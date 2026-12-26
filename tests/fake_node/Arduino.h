// Just enough of Arduino to run the sketch on a computer, with a pretend clamp and lamp.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, A0 = 0, D0 = 0, D6 = 6, D7 = 7 };
extern uint32_t fakeMs, fakeUs;
extern bool fakeWireStuck;       // the data wire is held LOW
extern double fakeMa, fakeMiddleMv;  // the lamp's current, and what the clamp's signal rides on
inline uint32_t millis() { return fakeMs; }
inline uint32_t micros() { return fakeUs += 50; }
inline void delay(uint32_t ms) { fakeMs += ms; }
inline void delayMicroseconds(uint32_t) {}
inline void pinMode(uint8_t, uint8_t) {}
inline void digitalWrite(uint8_t, uint8_t) {}
inline int digitalRead(uint8_t pin) { return pin == D7 && fakeWireStuck ? LOW : HIGH; }
inline void analogSampleTime(uint8_t) {}
inline int analogRead(uint8_t) {
  static uint32_t seed = 1;
  double noise = 0;  // about 1.4 mV
  for (int i = 0; i < 12; i++) noise += ((seed = seed * 1664525 + 1013904223) >> 16) / 65536.0;
  const double mv = fakeMiddleMv + (noise - 6) * 1.4 + fakeMa / 5 * sqrt(2.0) * sin(2 * M_PI * 50 * fakeUs / 1e6);
  const double steps = mv * 4096 / 3000;
  return steps < 0 ? 0 : steps > 4095 ? 4095 : static_cast<int>(steps + 0.5);
}
struct FakeSerial {
  template <class T> void print(T) {}
};
