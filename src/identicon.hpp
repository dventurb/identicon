#pragma once

#include <array>
#include <cstdint>

#include "hsl.hpp"
#include "image.hpp"
#include "rgb.hpp"

class Identicon {
  public:
    explicit Identicon(std::array<uint8_t, 16> source);
    RgbImage image();

  private:
    std::array<bool, 25> pixels();
    Rgb foreground();
    void rect(RgbImage &image, std::size_t x0, std::size_t y0, std::size_t x1, std::size_t y1, const Rgb &color);
    static float map(uint16_t value, float start1, float stop1, float start2, float stop2);

    std::array<uint8_t, 16> source_;
    std::size_t size_;
};
