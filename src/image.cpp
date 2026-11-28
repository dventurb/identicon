#include "image.hpp"

RgbImage::RgbImage(std::size_t width, std::size_t height, const Rgb color) : width_(width), height_(height) {
  buffer_.resize(width * height * 3, 0);

  for (std::size_t y = 0; y < height_; y++) {
    for (std::size_t x = 0; x < width_; x++ ) {
      put_pixel(x, y, color);
    }
  }
}

std::size_t RgbImage::width() const {
  return width_;
}

std::size_t RgbImage::height() const {
  return height_;
}

std::size_t RgbImage::size() const {
  return buffer_.size();
}

const std::vector<std::uint8_t>& RgbImage::pixels() const {
  return buffer_;
}

void RgbImage::put_pixel(std::size_t x, std::size_t y, const Rgb color) {
  int idx = (y * width_ + x) * 3;

  buffer_[idx] = color.r;
  buffer_[idx + 1] = color.g;
  buffer_[idx + 2] = color.b;
}
