#include <array>
#include <cstdint>
#include <iostream>
#include <string>

#include "option.hpp"
#include "identicon.hpp"
#include "md5.hpp"
#include "ppm.hpp"

int main (int argc, char *argv[]) 
{
  std::string username{};
  std::string filename{};

  int option;
  while ((option = get_option(argc, argv, "i:o:")) != -1)
  {
    switch (option) 
    {
      case 'i':
        username = opt_arg;
        break;
      case 'o':
        filename = opt_arg;
        break;
      default:
        break;
    }
  }

  if (username.empty() || filename.empty()) 
  {
    std::cout << "Usage: ./identicon -i <username> -o <filename>\n";
    return 1;
  }

  std::array<uint8_t, 16> hash = md5(username);

  Identicon identicon(hash);  
  RgbImage image = identicon.image();

  write_ppm(image, filename);

  return 0;
}
