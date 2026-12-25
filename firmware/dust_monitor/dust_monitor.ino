// Solar dust monitor: Seeed XIAO nRF52840 + Wio-SX1262 + a Plantower PMS7003 dust sensor.
// Every half hour it runs the sensor's fan and laser for 45 seconds, takes the mean of the last
// 15, and reports. In between, the sensor has no power at all. Sleeping, radio, LoRaWAN and
// settings are in sensor_node.h, which every sensor product shares.
#include "dust_math.h"
#include "sensor_node.h"

constexpr uint8_t PIN_FAN_POWER = D6;  // HIGH: two transistors give the step-up board and the sensor the battery
constexpr uint8_t PIN_SENSOR_DATA = D7;  // the sensor's TX
constexpr uint8_t PIN_NOT_WIRED = D0;    // the serial port wants a sending pin too. Nothing is connected to it

constexpr uint8_t FAULT_AFTER = 2;  // failed measurements in a row, so that one bad moment is no fault
uint8_t failures = 0;

void sensorOn() {
  digitalWrite(PIN_FAN_POWER, HIGH);
  Serial1.setPins(PIN_SENSOR_DATA, PIN_NOT_WIRED);
  Serial1.begin(9600);
}

void sensorOff() {
  digitalWrite(PIN_FAN_POWER, LOW);  // first, so that nothing below can leave the fan running
  // The port only closes cleanly after it has sent something once.
  Serial1.write(static_cast<uint8_t>(0));
  Serial1.flush();
  Serial1.end();
  pinMode(PIN_NOT_WIRED, INPUT);
  pinMode(PIN_SENSOR_DATA, INPUT_PULLDOWN);
}

// Runs the sensor once. False if it says nothing sensible.
bool look(dust::Mean& mean) {
  dust::Parser parser;
  bool heard = false;
  sensorOn();
  const uint32_t start = millis();
  while (true) {
    const uint32_t passed = millis() - start;
    if (passed >= WARM_UP_MS + SAMPLE_MS) break;
    if (!heard && passed >= FIRST_WORD_MS) break;  // no answer: do not run the fan for nothing
    while (Serial1.available()) {
      if (!parser.take(static_cast<uint8_t>(Serial1.read()))) continue;
      heard = true;
      if (passed >= WARM_UP_MS) mean.add(parser.frame());
    }
    delay(20);  // 19 bytes at 9600 baud, and the port keeps 64
  }
  sensorOff();
  return mean.count() >= FEWEST_MESSAGES && !mean.blind();
}

// ---------- What every sensor product has to give ----------

void prepareSensor() {
  digitalWrite(PIN_FAN_POWER, LOW);
  pinMode(PIN_FAN_POWER, OUTPUT);
  digitalWrite(PIN_FAN_POWER, LOW);
  pinMode(PIN_SENSOR_DATA, INPUT_PULLDOWN);  // a sensor without power must not leave the wire floating
}

void measure(sensorlink::Report& report, float) {
  dust::Mean mean;
  const bool good = look(mean);
  if (good) failures = 0;
  else if (failures < FAULT_AFTER) failures++;
  LOG("Dust: %lu messages, %s\n", static_cast<unsigned long>(mean.count()), good ? "good" : "no good reading");
  if (good) {
    const int32_t scale = setting(sensorlink::kScale);
    // The receiver takes the first value as the main one.
    report.values.add(sensorlink::kPm25, mean.pm25(scale));
    report.values.add(sensorlink::kPm1, mean.pm1(scale));
    report.values.add(sensorlink::kPm10, mean.pm10(scale));
  }
  report.values.add(sensorlink::kSensorFault, failures >= FAULT_AFTER);
}

void setup() { beginNode(); }
void loop() { runNode(); }
