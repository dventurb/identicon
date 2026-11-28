#include "identicon.hpp"

#include "nibbler.hpp"

#include <iostream>

Identicon::Identicon(std::array<uint8_t, 16> source) : source_(source), size_(420) {};

std::array<bool, 25> Identicon::pixels() {
  Nibbler nibbles{source_};

  std::array<bool, 25> pixels{};

  for (int col = 2; col >= 0; col--) {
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
  std::uint16_t h = (source_[12] << 8) | source_[13];
  std::uint16_t s = source_[14];
  std::uint16_t l = source_[15];

  float hue = map(h, 0.0f, 4095.0f, 0.0f, 360.0f);
  float sat = map(s, 0.0f, 255.0f, 0.0f, 20.0f);
  float lum = map(l, 0.0f, 255.0f, 0.0f, 20.0f);

  Hsl hsl{hue, 65.0f - sat, 75.0f - lum};

  return hsl.rgb();
}

float Identicon::map(uint16_t value, float start1, float stop1, float start2, float stop2) {
  return start2 + (static_cast<float>(value) - start1) * (stop2 - start2) / (stop1 - start1);
}

void Identicon::rect(RgbImage &image, std::size_t x0, std::size_t y0, std::size_t x1, std::size_t y1, const Rgb &color) 
{
  for (std::size_t x = x0; x < x1; x++) {
    for (std::size_t y = y0; y < y1; y++) {
      image.put_pixel(x, y, color);
    }
  }
}

RgbImage Identicon::image() {
  const std::size_t pixel_size = 70;
  const std::size_t sprite_size = 5;
  const std::size_t margin = pixel_size / 2;

  Rgb background = {
    .r = 240, 
    .g = 240,
    .b = 240,
  };

  Rgb foreground_color = foreground();

  std::cout << "RGB(" << static_cast<float>(foreground_color.r) << ", " << static_cast<float>(foreground_color.g) << ", " << static_cast<float>(foreground_color.b) << ")\n";

  RgbImage image{size_, size_, background};

  std::array<bool, 25> pixels_values = pixels();

  for (std::size_t row = 0; row < sprite_size; row++)
  {
    for (std::size_t col = 0; col < sprite_size; col++) {

      const std::size_t idx = row * sprite_size + col;
      const bool painted = pixels_values[idx];

      if (painted) {
        std::size_t x = col * pixel_size;
        std::size_t y = row * pixel_size;

        rect(
            image, 
            (x + margin), 
            (y + margin), 
            (x + pixel_size + margin), 
            (y + pixel_size + margin), 
            foreground_color
            );
      }
    }
  }

  return image;
}
