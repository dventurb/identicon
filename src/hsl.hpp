#pragma once

#include <cstdint>

struct Rgb {
  std::uint8_t r;
  std::uint8_t g;
  std::uint8_t b;
};

class Hsl {
  public:
    explicit Hsl(float hue, float saturation, float lightness);
    Rgb rgb();

  private:
    float hue_;
    float saturation_;
    float lightness_;

    float hue_to_rgb(const int channel);
};
