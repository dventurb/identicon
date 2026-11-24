#include "nibbler.hpp"

using std::array;
using std::uint8_t;
using std::size_t;

array<uint8_t, 32> nibbles(const array<uint8_t, 16> &arr) {
  array<uint8_t, 32> out{};
  size_t index = 0;

  for (auto n : arr) {
    out[index++] = n >> 4;
    out[index++] = n & 0b00001111; // 
  }

  return out;
}
