#include "nibbler.hpp"
#include <iostream>

Nibbler::Nibbler(std::span<const std::uint8_t> bytes) : bytes_(bytes) {}

std::optional<std::uint8_t> Nibbler::next() {
  if (index_ >= bytes_.size() * 2) {
    return std::nullopt;
  }

  std::uint8_t byte = bytes_[index_ / 2];
  
  std::uint8_t nibble = (index_ & 1) ? (byte & 0b00001111) :  (byte >> 4);
  
  index_++;

  return nibble;
}

std::array<std::uint8_t, 32> Nibbler::get() {
  std::array<std::uint8_t, 32> out{};

  size_t idx = 0;
  while (auto n = Nibbler::next()) {
    out[idx++] = n.value();
  }

  return out;
}
