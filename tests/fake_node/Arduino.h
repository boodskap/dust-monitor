// Just enough of Arduino to run the sketch on a computer. Time passes only in delay(). D6 and the
// serial port lead to a pretend dust sensor in test_sketch.cpp.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, INPUT_PULLDOWN, D0 = 0, D6 = 6, D7 = 7 };
extern uint32_t fakeMs;
inline uint32_t millis() { return fakeMs; }
void delay(uint32_t ms);
void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite(uint8_t pin, uint8_t level);
#define LOG(...) do {} while (0)

struct FakePort {
  bool open = false, hasSent = false;
  int rx = -1, tx = -1;
  void setPins(int r, int t) { rx = r; tx = t; }
  void begin(long baud);
  void end();
  int available();
  int read();
  void write(uint8_t) { hasSent = true; }
  void flush() {}
};
extern FakePort Serial1;
