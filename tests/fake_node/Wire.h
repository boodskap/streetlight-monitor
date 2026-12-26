// A pretend BH1750 on the I2C wires.
#pragma once
#include "Arduino.h"

extern bool fakeChipThere;
extern double fakeLux;

struct TwoWire {
  bool on = false, ready = false;
  uint8_t in[2], at = 0;
  uint8_t command = 0;
  uint32_t startedMs = 0;
  void setPins(uint8_t, uint8_t) {}
  void begin() { on = true; }
  void end() { on = false; }
  void setClock(uint32_t) {}
  void beginTransmission(uint8_t) {}
  void write(uint8_t b) { command = b; }
  uint8_t endTransmission(bool = true) {
    if (!on || !fakeChipThere) return 2;
    if (command == 0x20) startedMs = millis(), ready = true;
    return 0;
  }
  uint8_t requestFrom(uint8_t, uint8_t size) {
    if (!on || !fakeChipThere) return 0;
    const double steps = fakeLux * 1.2;
    // The data sheet: at most 180 ms for one look
    const uint16_t v = !ready || millis() - startedMs < 180 ? 0 : steps > 65535 ? 65535 : static_cast<uint16_t>(steps);
    ready = false;
    in[0] = v >> 8; in[1] = v & 255; at = 0;
    return size;
  }
  int read() { return in[at++]; }
};
extern TwoWire Wire;
