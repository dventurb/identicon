#pragma once 

#include <cstdint>
#include <span>
#include <optional>
#include <cstddef>
#include <array>

class Nibbler {
  public:
    explicit Nibbler(std::span<const std::uint8_t> bytes);
    std::optional<std::uint8_t> next();
    std::array<std::uint8_t, 32> get();

  private:
    std::span<const std::uint8_t> bytes_;
    std::size_t index_ = 0;
};
