// Runs the sketch itself against a pretend lamp, clamp and light sensor. On a computer: tests/run.sh
#include <cstdio>

#include "streetlight_monitor.ino"

uint32_t fakeMs = 0, fakeUs = 0;
bool fakeWireStuck = false, fakeChipThere = true;
double fakeMa = 0, fakeMiddleMv = 1650, fakeLux = 2000;
uint16_t fakeBatteryMv = 4000;
std::map<uint8_t, int32_t> fakeSettings;
TwoWire Wire;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

using namespace sensorlink;
static bool receiverThere = true;
static int early = 0;
static Report last;
static void round() {
  last = Report();
  measure(last, 25);
  delay(400);  // the radio
  reported(receiverThere);
}
static int get(uint8_t code) { return last.values.get(code, -99999); }
static bool has(uint8_t code) { return get(code) != -99999; }
static bool near(int a, int b, int by) { return a >= b - by && a <= b + by; }
// Sleeps like sensor_node.h. Returns how many reports went out early
static int sleepMin(uint32_t minutes) {
  const int before = early;
  for (const uint32_t start = millis(); millis() - start < minutes * 60000;) {
    if (reportNow()) early++, round();
    CHECK(!Wire.on);
    delay(SLEEP_STEP_MS);
  }
  return early - before;
}
static void lamp(double ma) { fakeMa = ma; }
static void night() { fakeLux = 0.8; }
static void day() { fakeLux = 900; }

int main() {
  setup();
  // A day with the lamp off
  round();
  CHECK(last.values.list[0].code == kLampOn && last.values.count == 5);
  CHECK(get(kLampOn) == 0 && get(kLampFault) == 0 && get(kSensorFault) == 0);
  CHECK(near(get(kLight), 2000, 2) && get(kCurrent) < 8);
  day();
  CHECK(sleepMin(600) == 0);

  // Dusk: dark for ten minutes before the lamp comes on. No fault, one report
  fakeLux = 6;
  CHECK(sleepMin(10) == 0);
  lamp(220);
  CHECK(sleepMin(3) == 1 && get(kLampOn) == 1 && get(kLampFault) == 0 && near(get(kCurrent), 220, 6));
  night();
  CHECK(sleepMin(600) == 0);
  // Morning: it burns for a quarter of an hour in daylight, then goes off
  day();
  CHECK(sleepMin(15) == 0);
  lamp(0);
  CHECK(sleepMin(300) == 1 && get(kLampOn) == 0 && get(kLampFault) == 0);

  // A dead lamp: told once, after half an hour of darkness, cars or not
  night();
  CHECK(sleepMin(12) == 0);
  fakeLux = 40;  // headlights, for two looks
  CHECK(sleepMin(2) == 0);
  night();
  CHECK(sleepMin(14) == 0);
  CHECK(sleepMin(5) == 1 && get(kLampFault) == 1 && get(kLampOn) == 0);
  CHECK(sleepMin(500) == 0);
  // It does not count as mended when the sun rises
  day();
  CHECK(sleepMin(600) == 0);
  round();
  CHECK(get(kLampFault) == 1);
  // Mended, and tried by day for five minutes
  lamp(220);
  CHECK(sleepMin(5) == 1 && get(kLampFault) == 0 && get(kLampOn) == 1);
  // Then forgotten: burning by day is a fault too
  CHECK(sleepMin(40) == 1 && get(kLampFault) == 1 && get(kLampOn) == 1);
  night();
  CHECK(sleepMin(300) == 0 && watch.fault() == street::kDayBurn);
  lamp(0);
  day();
  CHECK(sleepMin(10) == 1 && get(kLampFault) == 0);

  // The lamp's own light on the ground, when it is lit at night, changes nothing
  lamp(220);
  fakeLux = 30;
  CHECK(sleepMin(400) == 1 && get(kLampFault) == 0);
  // Dimmed to half at midnight: fine. Most of its LEDs dead, with the limit set to 40 %: a fault
  fakeSettings[kLampMa] = 88;
  lamp(110);
  CHECK(sleepMin(120) == 0);
  night();
  lamp(60);
  CHECK(sleepMin(45) == 2 && get(kLampFault) == 1 && get(kLampOn) == 0 && near(get(kCurrent), 60, 5));
  // Just at the limit it does not flutter
  lamp(95);
  CHECK(sleepMin(5) == 1 && get(kLampOn) == 1);
  lamp(80);
  CHECK(sleepMin(60) == 0);
  fakeSettings.clear();

  // A worn-out lamp that goes off and on again every ten minutes
  day();
  lamp(0);
  sleepMin(120);
  CHECK(get(kLampFault) == 0);
  night();
  for (int i = 0; i < 5; i++) {
    lamp(900);
    sleepMin(6);
    lamp(0);
    sleepMin(4);
  }
  CHECK(get(kLampFault) == 0);
  lamp(900);
  sleepMin(2);
  CHECK(get(kLampFault) == 1 && watch.fault() == street::kCycling);
  sleepMin(60);
  CHECK(watch.fault() == street::kCycling);  // still, an hour later
  lamp(0);
  day();
  sleepMin(300);
  CHECK(watch.fault() == street::kCycling);  // the day cures nothing
  night();
  lamp(900);
  sleepMin(200);
  CHECK(get(kLampFault) == 0);

  // The light sensor is lost: said once, and no word about the lamp's fault
  fakeChipThere = false;
  CHECK(sleepMin(1) == 0);
  CHECK(sleepMin(10) == 1 && get(kSensorFault) == 1 && !has(kLight) && !has(kLampFault) && get(kLampOn) == 1);
  fakeChipThere = true;
  fakeWireStuck = true;
  CHECK(sleepMin(10) == 0);
  fakeWireStuck = false;
  CHECK(sleepMin(10) == 1 && get(kSensorFault) == 0 && get(kLampFault) == 0);

  // The clamp's middle voltage is wrong, as with a D0 pin that was not cut
  fakeMiddleMv = 2900;
  CHECK(sleepMin(10) == 1 && get(kSensorFault) == 1 && !has(kLampOn) && !has(kCurrent) && !has(kLampFault) && has(kLight));
  fakeMiddleMv = 1650;
  CHECK(sleepMin(10) >= 1 && get(kSensorFault) == 0 && get(kLampOn) == 1);
  // The clamp's lead is cut: looks like a dead lamp, so it is not silent
  lamp(0);
  CHECK(sleepMin(60) == 2 && get(kLampFault) == 1);

  // The receiver is away: the news is kept until it is back
  lamp(220);
  receiverThere = false;
  CHECK(sleepMin(3) > 1);
  receiverThere = true;
  sleepMin(1);
  CHECK(sleepMin(20) == 0 && get(kLampFault) == 0);

  // An almost empty battery: no looks, so no reports
  fakeBatteryMv = 3200;
  lamp(0);
  CHECK(sleepMin(120) == 0);
  fakeBatteryMv = 3900;

  // Small and large lamps
  for (const double ma : {60.0, 90.0, 500.0, 2000.0, 5000.0}) {
    lamp(ma);
    round();
    CHECK(near(get(kCurrent), ma, ma * 0.02 + 4));
  }

  std::printf(failures ? "%d checks failed\n" : "All checks passed\n", failures);
  return failures ? 1 : 0;
}
