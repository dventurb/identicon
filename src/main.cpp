#include <array>
#include <cstdint>
#include <iostream>
#include <iomanip>
#include "nibbler.hpp"

int main (int argc, char *argv[]) {
  std::array<std::uint8_t, 16> arr {
    0xe9, 0x9a, 0x18, 0xc4, 
    0x28, 0xcb, 0x38, 0xd5, 
    0xf2, 0x60, 0x85, 0x36, 
    0x78, 0x92,0x2e, 0x03
  };

  std::array<std::uint8_t, 32> out = nibbles(arr);

  for(auto n : out) {
    std::cout << std::hex << static_cast<unsigned>(n) << '\n';
  }

  return 0;
}
