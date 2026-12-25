// Reading the messages of a Plantower PMS7003 dust sensor, and averaging them. It uses no Arduino
// code, so it can also be tested on a computer.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace dust {

// Micrograms in a cubic metre of air, and particles above 0.3 um in a tenth of a litre
struct Frame {
  uint16_t pm1 = 0, pm25 = 0, pm10 = 0;
  uint16_t particles = 0;
};

// Finds messages in the stream of bytes: "BM", a length of 28, 13 numbers of two bytes with the
// high byte first, and the sum of all bytes before it.
class Parser {
 public:
  static constexpr size_t kSize = 32;

  void restart() { at_ = 0; }
  // True when this byte completes a good message, which is then in frame().
  bool take(uint8_t b) {
    data_[at_++] = b;
    if (at_ == kSize) {
      if (good()) {
        at_ = 0;
        read();
        return true;
      }
      dropOne();
    }
    // Whatever cannot be the start of a message goes, but a real start inside it stays.
    while (at_ > 0 && !couldBeStart()) dropOne();
    return false;
  }
  const Frame& frame() const { return frame_; }

 private:
  uint16_t word(size_t i) const { return static_cast<uint16_t>(data_[i] << 8 | data_[i + 1]); }
  bool couldBeStart() const {
    static constexpr uint8_t head[4] = {0x42, 0x4D, 0x00, 28};
    for (size_t i = 0; i < 4 && i < at_; i++) if (data_[i] != head[i]) return false;
    return true;
  }
  void dropOne() {
    at_--;
    for (size_t i = 0; i < at_; i++) data_[i] = data_[i + 1];
  }
  bool good() const {
    uint16_t sum = 0;
    for (size_t i = 0; i < kSize - 2; i++) sum += data_[i];
    return couldBeStart() && sum == word(kSize - 2);
  }
  void read() {
    // Numbers 4 to 6 are the ones for ordinary air. 1 to 3 are for the maker's test dust.
    frame_.pm1 = word(10);
    frame_.pm25 = word(12);
    frame_.pm10 = word(14);
    frame_.particles = word(16);
  }

  uint8_t data_[kSize];
  size_t at_ = 0;
  Frame frame_;
};

// Mean of all messages of one measurement, in tenths of a microgram
class Mean {
 public:
  void add(const Frame& f) {
    count_++;
    pm1_ += f.pm1;
    pm25_ += f.pm25;
    pm10_ += f.pm10;
    particles_ += f.particles;
  }
  uint32_t count() const { return count_; }
  // Outdoor air is never without particles. Not one in any message means that the laser, the
  // light sensor or the fan has stopped, or that something covers the inlet.
  bool blind() const { return count_ > 0 && particles_ == 0; }
  int32_t pm1(int32_t scalePerMille) const { return tenths(pm1_, scalePerMille); }
  int32_t pm25(int32_t scalePerMille) const { return tenths(pm25_, scalePerMille); }
  int32_t pm10(int32_t scalePerMille) const { return tenths(pm10_, scalePerMille); }

 private:
  int32_t tenths(uint32_t sum, int32_t scalePerMille) const {
    if (count_ == 0) return 0;
    const uint64_t bottom = static_cast<uint64_t>(count_) * 100;
    const uint64_t v = (static_cast<uint64_t>(sum) * scalePerMille + bottom / 2) / bottom;
    return v > INT32_MAX ? INT32_MAX : static_cast<int32_t>(v);
  }

  uint32_t count_ = 0, pm1_ = 0, pm25_ = 0, pm10_ = 0, particles_ = 0;
};

}  // namespace dust
