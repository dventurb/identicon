#include <array>
#include <cstdint>
#include <iostream>
#include <iomanip>

#include "identicon.hpp"
#include "md5.hpp"
#include "ppm.hpp"

int main (int argc, char *argv[]) {
  if (argc != 3) {
    std::cout << "Usage: ./identicon <username> <filename>\n";
    return 1;
  }

  std::string username = argv[1];
  std::string filename = argv[2];

  std::array<uint8_t, 16> hash = md5(username);

  Identicon identicon(hash);  
  RgbImage image = identicon.image();

  write_ppm(image, filename);

  return 0;
}
