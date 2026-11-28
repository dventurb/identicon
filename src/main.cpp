#include <array>
#include <cstdint>
#include <iostream>
#include <iomanip>

#include "identicon.hpp"
#include "ppm.hpp"

int main (int argc, char *argv[]) {
  std::array<std::uint8_t, 16> in = 
  {
    0x5d, 0x41, 0x40, 0x2a,
    0xbc, 0x4b, 0x2a, 0x76,
    0xb9, 0x71, 0x9d, 0x91,
    0x10, 0x17, 0xc5, 0x92
  };

  Identicon identicon(in);  
  RgbImage image = identicon.image();
  write_ppm(image, "output.ppm");

  return 0;
}
