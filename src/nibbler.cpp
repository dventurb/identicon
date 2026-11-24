#include "nibbler.hpp"

Nibbler::Nibbler(std::span<const std::uint8_t> bytes) : bytes_(bytes) {}

std::optional<std::uint8_t> Nibbler::next() {
  if (index_ >= bytes_.size() * 2) {
    return std::nullopt;
  }

  std::uint8_t byte = bytes_[index_ / 2];
  
  std::uint8_t nibble = (index_ & 1) ? byte & 0b00001111 :  byte >> 4;
  
  index_++;

  return nibble;
}
