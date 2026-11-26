#include <array>
#include <cstdint>
#include <iostream>
#include <iomanip>

#include "nibbler.hpp"
#include "hsl.hpp"

int main (int argc, char *argv[]) {
  /*
  std::array<std::uint8_t, 16> in {
    0xe9, 0x9a, 0x18, 0xc4, 
    0x28, 0xcb, 0x38, 0xd5, 
    0xf2, 0x60, 0x85, 0x36, 
    0x78, 0x92,0x2e, 0x03
  };

  Nibbler nibbler{in};
  std::array<std::uint8_t, 32> out = nibbler.get();

  float h = ((out[25] << 8) | (out[26] << 4) | out[27]) * 360.0f / 4095.0f;
  float s = ((out[28] << 4) | out[29]) * 100.0f / 255.0f;
  float l = ((out[30] << 4) | out[31]) * 100.0f / 255.0f;

  */

  float samples[6][3] = {
    {0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 100.0f},
    {0.0f, 100.0f, 50.0f},
    {120.0f, 100.0f, 50.0f},
    {240.0f, 100.0f, 50.0f},
    {290.637f, 52.529f, 59.863f},
  };

  for (int i = 0; i < 6; i++) {
    Hsl hsl{samples[i][0], samples[i][1], samples[i][2]};
    Rgb rgb = hsl.rgb();

    std::cout << "HSL(" << samples[i][0] << ", " << samples[i][1] << "," << samples[i][2] << ") " " ";
    std::cout << "RGB(" << static_cast<float>(rgb.r) << ", " << static_cast<float>(rgb.g) << ", " << static_cast<float>(rgb.b) << ")" << "\n";
  }

  return 0;
}
