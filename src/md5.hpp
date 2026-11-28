#pragma once 

#include <cstdint>
#include <array>
#include <string>

std::array<uint8_t, 16> md5(const std::string &input);
