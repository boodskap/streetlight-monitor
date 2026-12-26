// Streetlight monitor: Seeed XIAO nRF52840 + Wio-SX1262 + SCT-013-005 current clamp + BH1750 light
// sensor. Once a minute it looks at the lamp's current and at the light outside, and reports a lamp that
// is dark at night, burns by day, or goes off and on. What counts as a fault is in street_logic.h.
// Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
//
// It only watches. It can't switch the lamp, and it must not be used to tell whether a wire is live.
#include "sensor_node.h"

#include "light_chip.h"
#include "street_logic.h"

// D0, the only analog pin that is free. The radio board has a 10 k resistor to 3V3 and a button on
// it, so the XIAO's D0 pin must be cut before the two boards are joined. See the README.
constexpr uint8_t PIN_CLAMP = A0;
// The chip reads up to 3.0 V in 4096 steps
constexpr float MV_PER_STEP = 3000.0f / 4096.0f;

LightChip lightChip(D7, D6);  // SDA, SCL
street::Watch watch;
street::Trust clampTrust, lightTrust;
uint32_t lastMa = 0, lastLux = 0;
uint32_t lookedAt = 0;
bool untold = false;      // something changed that no report has told yet

// Seconds since power-up. millis() starts again after 49 days, so the seconds are counted here.
uint32_t nowSeconds() {
  static uint32_t seconds = 0, countedMs = 0;
  const uint32_t whole = (millis() - countedMs) / 1000;
  seconds += whole;
  countedMs += whole * 1000;
  return seconds;
}

street::RmsMeter readClamp() {
  street::RmsMeter meter;
  const uint32_t start = micros();
  // 400 readings in 200 ms: 10 whole cycles at 50 Hz, 12 at 60 Hz
  for (uint32_t i = 0; i < 400; i++) {
    while (micros() - start < i * 500) {}
    meter.add(analogRead(PIN_CLAMP));
  }
  return meter;
}

void look() {
  lookedAt = millis();
  const bool faultBefore = clampTrust.fault() || lightTrust.fault();

  const street::RmsMeter clamp = readClamp();
  const float middleMv = clamp.middle() * MV_PER_STEP;
  clampTrust.look(middleMv >= MIDDLE_MIN_MV && middleMv <= MIDDLE_MAX_MV);
  lightTrust.look(lightChip.read(lastLux));
  if ((clampTrust.fault() || lightTrust.fault()) != faultBefore) untold = true;

  if (clampTrust.fault()) watch.forgetTimes();
  if (clampTrust.fault() || !clampTrust.good()) return;

  street::Limits limits;
  limits.lampMa = setting(sensorlink::kLampMa);
  limits.darkLux = setting(sensorlink::kDarkLux);
  limits.delayS = setting(sensorlink::kAlarmDelayMin) * 60;
  lastMa = (clamp.milliamps(MV_PER_STEP * CLAMP_MA_PER_MV, NOISE_MA) + CLAMP_TURNS / 2) / CLAMP_TURNS;
  if (watch.look(nowSeconds(), lastMa, lightTrust.good(), lastLux, limits)) untold = true;
}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps. It also sees to it that a
// receiver that does not answer is not called too often.
bool reportNow() {
  if (millis() - lookedAt >= LOOK_EVERY_MS && readBatteryMv() >= BATTERY_STOP_MV) look();
  return untold;
}

void reported(bool delivered) {
  if (delivered) untold = false;
}

void prepareSensor() {
  pinMode(PIN_CLAMP, INPUT);
  analogSampleTime(10);  // microseconds: the 10 k resistor before the pin needs more than the usual 3
  delay(1500);           // the 1 uF capacitor fills up through 470 k
}

void measure(sensorlink::Report& report, float) {
  look();
  // The receiver shows the first one large. The alarms come next, so that they are not the
  // ones left behind when a slow LoRaWAN link has little room.
  // With a broken clamp or light sensor its reading is left out: an invented one could pass for "all is well".
  if (!clampTrust.fault()) report.values.add(sensorlink::kLampOn, watch.on());
  // A fault that was found stays known. "No fault" needs both sensors
  const bool fault = clampTrust.fault() || lightTrust.fault();
  const bool lampFault = watch.fault() != street::kNone;
  if (lampFault || !fault) report.values.add(sensorlink::kLampFault, lampFault);
  report.values.add(sensorlink::kSensorFault, fault);
  if (!lightTrust.fault()) report.values.add(sensorlink::kLight, lastLux);
  if (!clampTrust.fault()) report.values.add(sensorlink::kCurrent, lastMa);
}

void setup() { beginNode(); }
void loop() { runNode(); }
