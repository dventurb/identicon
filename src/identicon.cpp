#include "identicon.hpp"

#include "nibbler.hpp"

Identicon::Identicon(std::array<uint8_t, 32> source) : source_(source) {};

std::array<bool, 25> Identicon::pixels() {
  Nibbler nibbles{source_};

  std::array<bool, 25> pixels{};

  for (int col = 0; col < 3; col++) {
    for (int row = 0; row < 5; row++) {
      int idx = col + row * 5;
      int mirror_col = 4 - col;
      int mirror_idx = mirror_col + row * 5;

      bool paint = ((nibbles.next().value() & 1) == 0) ? true : false;
      pixels[idx] = paint;
      pixels[mirror_idx] = paint;
    }
  }

  return pixels;
}

Rgb Identicon::foreground() {
  std::uint16_t h = (source_[25] << 8) | (source_[26] << 4) | source_[27];
  std::uint16_t s = (source_[28] << 4) | source_[29];
  std::uint16_t l = (source_[30] << 4) | source_[31];

  float hue = map(h, 0.0f, 4095.0f, 0.0f, 360.0f);
  float sat = map(s, 0.0f, 255.0f, 0.0f, 100.0f);
  float lum = map(l, 0.0f, 255.0f, 0.0f, 100.0f);

  Hsl hsl{hue, sat, lum};

  return hsl.rgb();
}

float Identicon::map(uint16_t value, float start1, float stop1, float start2, float stop2) {
  return start2 + (static_cast<float>(value) - start1) * (stop2 - start2) / (stop1 - start1);
}
