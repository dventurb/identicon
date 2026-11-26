#include "image.hpp"

RgbImage::RgbImage(std::size_t width, std::size_t height, Rgb color) : width_(width), height_(height) {
  buffer_.resize(width * height * 3, 0);

  for (std::size_t y = 0; y < height_; y++) {
    for (std::size_t x = 0; x < width_; x++ ) {
      put_pixel(x, y, color);
    }
  }
}

void RgbImage::put_pixel(std::size_t x, std::size_t y, Rgb color) {
  int idx = (y * width_ + x) * 3;

  buffer_[idx] = color.r;
  buffer_[idx + 1] = color.g;
  buffer_[idx + 2] = color.b;
}
