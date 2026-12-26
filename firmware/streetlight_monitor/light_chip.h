// Reads a BH1750 light sensor (board GY-302) over two wires, I2C, and lets it sleep in between.
// Commands and the scale are from ROHM's data sheet, BH1750FVI: one step is 1/1.2 lux.
#pragma once
#include <Arduino.h>
#include <Wire.h>

class LightChip {
 public:
  LightChip(uint8_t dataPin, uint8_t clockPin) : dataPin_(dataPin), clockPin_(clockPin) {}

  // Takes about 0.2 s. False if the chip doesn't answer. lux stays as it was then.
  bool read(uint32_t& lux) {
    if (!open()) return false;
    uint16_t steps = 0;
    // One look at 1 lux steps; the chip goes back to sleep by itself
    const bool good = send(0x01) && send(0x20) && (delay(200), fetch(steps));
    Wire.end();
    if (good) lux = (static_cast<uint32_t>(steps) * 5 + 3) / 6;
    return good;
  }

 private:
  static constexpr uint8_t kAddress = 0x23;  // with the board's ADDR pin open or at GND

  // With a wire pulled LOW, the Wire library would wait for ever and the sensor would fall silent.
  bool open() {
    pinMode(dataPin_, INPUT_PULLUP);
    pinMode(clockPin_, INPUT_PULLUP);
    delay(1);
    // A chip that was cut off in the middle of an answer lets go after nine clock pulses
    for (uint8_t i = 0; i < 9 && digitalRead(dataPin_) == LOW; i++) {
      pinMode(clockPin_, OUTPUT);
      digitalWrite(clockPin_, LOW);
      delayMicroseconds(10);
      pinMode(clockPin_, INPUT_PULLUP);
      delayMicroseconds(10);
    }
    const bool free = digitalRead(dataPin_) == HIGH && digitalRead(clockPin_) == HIGH;
    pinMode(dataPin_, INPUT);  // the resistors on the GY-302 hold them HIGH
    pinMode(clockPin_, INPUT);
    if (!free) return false;
    Wire.setPins(dataPin_, clockPin_);
    Wire.begin();
    Wire.setClock(100000);
    return true;
  }
  bool send(uint8_t command) {
    Wire.beginTransmission(kAddress);
    Wire.write(command);
    return Wire.endTransmission() == 0;
  }
  bool fetch(uint16_t& value) {
    if (Wire.requestFrom(kAddress, static_cast<uint8_t>(2)) != 2) return false;
    value = static_cast<uint16_t>(Wire.read() << 8);
    value |= static_cast<uint8_t>(Wire.read());
    return true;
  }

  const uint8_t dataPin_, clockPin_;
};
