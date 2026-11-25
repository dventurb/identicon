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
