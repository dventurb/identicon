#include "ppm.hpp"

#include <fstream>

void write_ppm(const RgbImage& image, const std::string &filename)
{
  std::ofstream out(filename, std::ios::binary);
  if (!out) return;

  out << "P6\n" << image.width() << " " << image.height() << "\n" << "255\n";

  out.write(reinterpret_cast<const char *>(image.pixels().data()), static_cast<std::streamsize>(image.size()));
}
