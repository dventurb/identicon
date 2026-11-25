#pragma once

#include <array>
#include <cstdint>

#include "hsl.hpp"

class Identicon {
  public:
    explicit Identicon(std::array<uint8_t, 32> source);

  private:
    std::array<bool, 25> pixels();
    Rgb foreground();
    float map(uint16_t value, float start1, float stop1, float start2, float stop2);

    std::array<uint8_t, 32> source_;
};
