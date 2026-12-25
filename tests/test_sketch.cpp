// Runs the sketch itself against a pretend PMS7003. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <deque>

#include "dust_monitor.ino"

static int failed = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failed++; } } while (0)

uint32_t fakeMs = 0;
int32_t fakeScale = 1000;
FakePort Serial1;

// ---------- The pretend sensor ----------

struct FakeSensor {
  bool fitted = true, blind = false, noisy = false;
  uint32_t everyMs = 2300, quietAfterMs = UINT32_MAX;  // steady air
  uint16_t settled = 42;
  bool powered = false;
  uint32_t onAt = 0, nextAt = 0, onFor = 0;
  std::deque<uint8_t> wire;

  void power(bool on) {
    if (on && !powered) { onAt = fakeMs; nextAt = fakeMs + 1500; }
    if (!on && powered) onFor = fakeMs - onAt;
    powered = on;
    if (!on) wire.clear();
  }
  void tick() {
    if (!fitted || !powered || static_cast<int32_t>(fakeMs - nextAt) < 0 || fakeMs - onAt > quietAfterMs) return;
    nextAt = fakeMs + everyMs;
    // While the fan is still starting the numbers are far off
    const uint16_t v = blind ? 0 : fakeMs - onAt < 29000 ? 7 : settled;
    const uint16_t words[13] = {1, 1, 1, uint16_t(v / 2), v, uint16_t(v * 2), uint16_t(v * 60), 0, 0, 0, 0, 0, 0};
    uint8_t b[32] = {0x42, 0x4D, 0, 28};
    for (int i = 0; i < 13; i++) { b[4 + 2 * i] = words[i] >> 8; b[5 + 2 * i] = words[i] & 255; }
    uint16_t sum = 0;
    for (int i = 0; i < 30; i++) sum += b[i];
    if (noisy) sum ^= 1;
    b[30] = sum >> 8;
    b[31] = sum & 255;
    if (Serial1.open) for (uint8_t x : b) wire.push_back(x);
    CHECK(wire.size() <= 64);  // the real port loses what does not fit
  }
};
static FakeSensor pms;

static uint8_t mode[8] = {}, level[8] = {};
static void apply() { pms.power(mode[D6] == OUTPUT && level[D6] == HIGH); }
void pinMode(uint8_t pin, uint8_t m) { mode[pin] = m; apply(); }
void digitalWrite(uint8_t pin, uint8_t l) { level[pin] = l; apply(); }
void delay(uint32_t ms) { while (ms--) { fakeMs++; pms.tick(); } }
void FakePort::begin(long baud) { CHECK(baud == 9600 && rx == D7 && tx != D6 && tx != D7); open = true; hasSent = false; }
void FakePort::end() { CHECK(hasSent); open = false; }  // the real one could wait for ever otherwise
int FakePort::available() { return static_cast<int>(pms.wire.size()); }
int FakePort::read() { const int b = pms.wire.front(); pms.wire.pop_front(); return b; }

static sensorlink::Report round() {
  sensorlink::Report r;
  measure(r, 25);
  // Whatever happened, the fan is off and the port is shut
  CHECK(!pms.powered && !Serial1.open && mode[D7] == INPUT_PULLDOWN);
  delay(1000);
  return r;
}
static int32_t value(const sensorlink::Report& r, uint8_t code) { return r.values.get(code, -9999); }

int main() {
  setup();
  CHECK(!pms.powered && mode[D6] == OUTPUT);

  sensorlink::Report r = round();
  CHECK(r.values.list[0].code == sensorlink::kPm25 && r.values.list[0].value == 420);  // nothing from the warm-up
  CHECK(value(r, sensorlink::kPm1) == 210 && value(r, sensorlink::kPm10) == 840);
  CHECK(value(r, sensorlink::kSensorFault) == 0);
  CHECK(pms.onFor >= 45000 && pms.onFor < 45100);
  // Quickly changing, very dirty air
  pms.everyMs = 200;
  pms.settled = 480;
  CHECK(value(round(), sensorlink::kPm25) == 4800);
  fakeScale = 600;
  CHECK(value(round(), sensorlink::kPm25) == 2880);
  fakeScale = 1000;
  pms.everyMs = 2300;
  pms.settled = 42;

  // A wire comes off: one bad look gives no numbers, the second one says so, and the fan stops early
  pms.fitted = false;
  r = round();
  CHECK(r.values.count == 1 && value(r, sensorlink::kSensorFault) == 0);
  CHECK(pms.onFor < 10100);
  r = round();
  CHECK(r.values.count == 1 && value(r, sensorlink::kSensorFault) == 1);
  pms.fitted = true;
  r = round();
  CHECK(value(r, sensorlink::kSensorFault) == 0 && value(r, sensorlink::kPm25) == 420);
  // No particles at all, damaged messages, and a sensor that falls silent half way
  pms.blind = true;
  round();
  r = round();
  CHECK(r.values.count == 1 && value(r, sensorlink::kSensorFault) == 1);
  pms.blind = false;
  round();
  pms.noisy = true;
  round();
  CHECK(value(round(), sensorlink::kSensorFault) == 1);
  pms.noisy = false;
  round();
  pms.quietAfterMs = 20000;
  round();
  CHECK(value(round(), sensorlink::kSensorFault) == 1);
  pms.quietAfterMs = UINT32_MAX;

  // The clock of the chip starts again at 0 after 49 days
  fakeMs = UINT32_MAX - 20000;
  r = round();
  CHECK(!pms.powered && pms.onFor >= 45000 && pms.onFor < 45100);

  std::printf(failed ? "%d checks failed\n" : "Sketch: all checks passed\n", failed);
  return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
