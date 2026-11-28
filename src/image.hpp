#pragma once

#include <cstddef>
#include <vector>
#include <cstdint>

#include "rgb.hpp"

class RgbImage {
public:
  explicit RgbImage(std::size_t width, std::size_t height, const Rgb color);
  void put_pixel(std::size_t x, std::size_t y, const Rgb color);
  size_t width() const;
  size_t height() const;
  size_t size() const;
  const std::vector<std::uint8_t> &pixels() const;

private:
  std::size_t width_;
  std::size_t height_;
  std::vector<std::uint8_t> buffer_;
};
