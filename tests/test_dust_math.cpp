// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "../firmware/dust_monitor/dust_math.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

typedef std::vector<uint8_t> Bytes;
static Bytes message(uint16_t pm1, uint16_t pm25, uint16_t pm10, uint16_t particles) {
  const uint16_t words[13] = {900, 901, 902, pm1, pm25, pm10, particles, 300, 60, 5, 1, 0, 0x9700};
  Bytes b = {0x42, 0x4D, 0, 28};
  for (uint16_t w : words) { b.push_back(w >> 8); b.push_back(w & 255); }
  uint16_t sum = 0;
  for (uint8_t v : b) sum += v;
  b.push_back(sum >> 8);
  b.push_back(sum & 255);
  return b;
}
static int feed(dust::Parser& p, const Bytes& b) {
  int good = 0;
  for (uint8_t v : b) good += p.take(v);
  return good;
}

int main() {
  dust::Parser p;
  CHECK(feed(p, message(12, 35, 48, 2400)) == 1);
  CHECK(p.frame().pm1 == 12 && p.frame().pm25 == 35 && p.frame().pm10 == 48 && p.frame().particles == 2400);
  CHECK(feed(p, message(300, 1000, 1200, 65535)) == 1 && p.frame().pm25 == 1000);

  // Joining in the middle of a message, and noise before one
  Bytes b = message(1, 2, 3, 4);
  CHECK(feed(p, Bytes(b.begin() + 9, b.end())) == 0);
  CHECK(feed(p, message(5, 6, 7, 8)) == 1 && p.frame().pm25 == 6);
  CHECK(feed(p, {0x42, 0x42, 0x4D, 0x42, 0xFF}) == 0);
  CHECK(feed(p, message(5, 9, 7, 8)) == 1 && p.frame().pm25 == 9);
  // A lost byte costs that message, but not the next one
  b = message(20, 30, 40, 500);
  b.erase(b.begin() + 12);
  const Bytes next = message(21, 31, 41, 501);
  b.insert(b.end(), next.begin(), next.end());
  CHECK(feed(p, b) == 1 && p.frame().pm25 == 31);
  // Every single damaged byte is found, or at least changes nothing that is used
  for (size_t i = 0; i < 32; i++) {
    dust::Parser q;
    b = message(20, 30, 40, 500);
    b[i] ^= 0x10;
    CHECK(feed(q, b) == 0);
    CHECK(feed(q, message(1, 2, 3, 4)) + feed(q, message(1, 2, 3, 4)) >= 1 && q.frame().pm25 == 2);
  }
  // Random bytes give nothing
  std::srand(1);
  int wrong = 0;
  for (int i = 0; i < 2000000; i++) wrong += p.take(std::rand() >> 7);
  CHECK(wrong == 0);

  dust::Mean m;
  CHECK(m.count() == 0 && m.pm25(1000) == 0 && !m.blind());
  dust::Frame f;
  f.pm1 = 10; f.pm25 = 20; f.pm10 = 30; f.particles = 0;
  m.add(f);
  CHECK(m.blind());
  f.pm25 = 21; f.particles = 900;
  m.add(f);
  m.add(f);
  CHECK(!m.blind() && m.count() == 3);
  CHECK(m.pm1(1000) == 100 && m.pm25(1000) == 207 && m.pm10(1000) == 300);
  CHECK(m.pm25(500) == 103 && m.pm25(1) == 0);
  dust::Mean big;  // no overflow
  f.pm25 = 65535;
  for (int i = 0; i < 100; i++) big.add(f);
  CHECK(big.pm25(1000) == 655350 && big.pm25(1000000) == 655350000);

  std::printf(failures ? "%d checks failed\n" : "Dust arithmetic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
