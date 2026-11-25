#pragma once

#include <array>
#include <cstdint>

class Identicon {
  public:
    explicit Identicon(std::array<uint8_t, 32> source);

  private:
    std::array<bool, 25> pixels();
    std::array<uint8_t, 32> source_;
};
