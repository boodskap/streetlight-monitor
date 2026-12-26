// Works out from the lamp's current and the light outside whether a streetlight does its job.
// It uses no Arduino code, so it can also be tested on a computer.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

namespace street {

// Effective (RMS) current from raw readings of the clamp. The clamp's signal rides on a steady
// voltage, which is taken off. The readings must cover whole mains cycles.
class RmsMeter {
 public:
  void add(uint16_t reading) {
    sum_ += reading;
    squares_ += static_cast<uint32_t>(reading) * reading;
    count_++;
  }
  // maPerStep: how many mA in the wire move the reading by one step. noiseMa: what is read with no current
  uint32_t milliamps(float maPerStep, float noiseMa) const {
    if (count_ == 0) return 0;
    const double mean = static_cast<double>(sum_) / count_;
    const double variance = static_cast<double>(squares_) / count_ - mean * mean;
    // Noise adds to a signal as squares do, so it is taken off the same way
    const double real = variance * maPerStep * maPerStep - static_cast<double>(noiseMa) * noiseMa;
    return real <= 0 ? 0 : static_cast<uint32_t>(sqrt(real) + 0.5);
  }
  // The steady voltage that the signal rides on, in steps of the reading
  uint32_t middle() const { return count_ ? static_cast<uint32_t>(sum_ / count_) : 0; }

 private:
  uint64_t sum_ = 0, squares_ = 0;
  uint32_t count_ = 0;
};

// Counts as faulty after three bad looks in a row, and as good again after three good ones.
// The first look counts at once.
class Trust {
 public:
  void look(bool good) {
    good_ = good;
    if (good != fault_) {
      opposite_ = 0;
    } else if (first_ || ++opposite_ >= 3) {
      opposite_ = 0;
      fault_ = !good;
    }
    first_ = false;
  }
  bool good() const { return good_; }  // this look
  bool fault() const { return fault_; }

 private:
  bool good_ = true, fault_ = false, first_ = true;
  uint8_t opposite_ = 0;
};

struct Limits {
  uint32_t lampMa = 50;     // a lit lamp draws at least this
  uint32_t darkLux = 10;    // dark below this
  uint32_t delayS = 1800;   // how long something has to be wrong
};

enum Fault : uint8_t {
  kNone,
  kDark,      // dark, and the lamp is not lit
  kDayBurn,   // full daylight, and the lamp is lit
  kCycling,   // goes off and on again and again in one night, as a worn-out lamp or driver does
};

// Something has been so for long enough. Two looks in a row that say otherwise (a car's headlights,
// a flicker) don't start the time again; a third one does.
class Lasting {
 public:
  bool look(uint32_t nowS, bool so, uint32_t delayS) {
    if (so) {
      if (!running_) sinceS_ = nowS;
      running_ = true;
      gaps_ = 0;
    } else if (running_ && ++gaps_ >= 3) {
      running_ = false;
    }
    return so && running_ && nowS - sinceS_ >= delayS;
  }
  void clear() { running_ = false; }

 private:
  bool running_ = false;
  uint8_t gaps_ = 0;
  uint32_t sinceS_ = 0;
};

// Follows the lamp from one look to the next.
class Watch {
 public:
  static constexpr uint32_t kDayTimes = 10;      // "full daylight" is this many times darkLux
  static constexpr uint8_t kStarts = 5;          // more starts than this in one night: cycling
  static constexpr uint32_t kSteadyS = 3 * 3600;  // lit for this long: no longer cycling

  // nowS: seconds since power-up. lightKnown: false if the light sensor doesn't answer.
  // Returns true if the lamp or the fault changed.
  bool look(uint32_t nowS, uint32_t ma, bool lightKnown, uint32_t lux, const Limits& l) {
    const bool wasOn = on_;
    const Fault before = fault_;
    // A lamp near the limit must not flutter: it goes off below 80 % of it
    on_ = ma >= (on_ ? l.lampMa - l.lampMa / 5 : l.lampMa);
    const bool changed = started_ && on_ != wasOn;
    if (on_ && !wasOn) {
      onSinceS_ = nowS;
      if (started_ && starts_ < 255) starts_++;
    }
    started_ = true;

    const bool dark = lightKnown && lux < l.darkLux;
    const bool day = lightKnown && lux >= l.darkLux * kDayTimes;
    // A new count each day. A lamp that was cycling is not cured by daylight, only by a steady night
    if (day && ++dayLooks_ >= 10) starts_ = 0;
    if (!day) dayLooks_ = 0;

    const bool darkTooLong = notLit_.look(nowS, dark && !on_, l.delayS);
    const bool dayTooLong = burning_.look(nowS, day && on_, l.delayS);

    // A fault stays until the lamp is seen to do right. A dead lamp stays dead when the sun rises,
    // and must not count as mended every morning.
    if (fault_ == kDark && on_) fault_ = kNone;
    if (fault_ == kDayBurn && !on_) fault_ = kNone;
    if (fault_ == kCycling && on_ && nowS - onSinceS_ >= kSteadyS) fault_ = kNone, starts_ = 0;
    if (starts_ > kStarts) fault_ = kCycling;
    if (fault_ == kNone || fault_ == kCycling) {
      if (darkTooLong) fault_ = kDark;
      if (dayTooLong) fault_ = kDayBurn;
    }
    return changed || (fault_ != kNone) != (before != kNone);
  }

  // What the lamp did while the clamp could not be read is not known
  void forgetTimes() {
    notLit_.clear();
    burning_.clear();
    started_ = on_ = false;
  }

  bool on() const { return on_; }
  Fault fault() const { return fault_; }

 private:
  bool on_ = false, started_ = false;
  Fault fault_ = kNone;
  Lasting notLit_, burning_;
  uint8_t starts_ = 0, dayLooks_ = 0;
  uint32_t onSinceS_ = 0;
};

}  // namespace street
