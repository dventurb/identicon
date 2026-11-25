#include "hsl.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>

Hsl::Hsl(float hue, float saturation, float lightness) : hue_(hue), saturation_(saturation), lightness_(lightness) {}

Rgb Hsl::rgb() {
  float r = hue_to_rgb(0) * 255.0f;
  float g = hue_to_rgb(8) * 255.0f;
  float b = hue_to_rgb(4) * 255.0f;


  Rgb rgb = {
    .r = static_cast<std::uint8_t>(std::lround(r)),
    .g = static_cast<std::uint8_t>(std::lround(g)),
    .b = static_cast<std::uint8_t>(std::lround(b)),
  };

  return rgb;
}

float Hsl::hue_to_rgb(const int channel) {
  float s = saturation_ / 100.0f;
  float l = lightness_ / 100.0f;

  float shifted = std::fmod(static_cast<float>(channel) + hue_ / 30.0f, 12.0f);
  if (shifted < 0.0f) shifted += 12.0f;

  float amplitude = s * std::min(l, 1.0f - l);

  float rising = shifted - 3.0f;
  float falling = 9.0f - shifted;

  return l - amplitude * std::max(-1.0f, std::min({rising, falling, 1.0f}));
}
