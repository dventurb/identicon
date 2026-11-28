#include "md5.hpp"

#include <openssl/evp.h>

std::array<uint8_t, 16> md5(const std::string &input)
{
  std::array<uint8_t, 16> hash{};

  EVP_Digest(input.data(), input.size(), hash.data(), nullptr, EVP_md5(), nullptr);

  return hash;
}
