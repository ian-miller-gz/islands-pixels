// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdint>
#include <cstring>

#include "picture.digest.hpp"

namespace {
using namespace PIXELS;

constexpr Word DIVISOR = 0xedb88320;
constexpr Whole VALUES = 256, STRIDE = 8, BITS = 8, LOW = VALUES - 1;

struct Tables {
  Word rows[STRIDE][VALUES] = {};
};

constexpr auto tables() -> Tables {
  Tables tables;
  for (Word value = 0; value < VALUES; ++value) {
    Word sum = value;
    for (Whole bit = 0; bit < BITS; ++bit)
      sum = sum >> 1 ^ ((sum & 1) != 0 ? DIVISOR : 0);
    tables.rows[0][value] = sum;
  }
  for (Whole row = 1; row < STRIDE; ++row)
    for (Whole value = 0; value < VALUES; ++value) {
      const Word before = tables.rows[row - 1][value];
      tables.rows[row][value] = before >> BITS ^ tables.rows[0][before & LOW];
    }
  return tables;
}
constexpr Tables TABLES = tables();

auto taken(const std::uint8_t *bytes, Word sum) -> Word {
  constexpr Whole FOUR = sizeof(Word);
  Word near = 0, far = 0, next = 0;
  std::memcpy(&near, bytes, FOUR);
  std::memcpy(&far, bytes + FOUR, FOUR);
  near ^= sum;
  for (Whole byte = 1; byte <= FOUR; ++byte) {
    next ^= ::TABLES.rows[::STRIDE - byte][near & ::LOW] ^
            ::TABLES.rows[FOUR - byte][far & ::LOW];
    near >>= ::BITS;
    far >>= ::BITS;
  }
  return next;
}

}  // namespace

auto PIXELS::PICTURE::checksum(const Byte *bytes, Whole count, Word before)
  -> Word {
  const auto *at = reinterpret_cast<const std::uint8_t *>(bytes);
  Word sum = ~before;
  for (; count >= ::STRIDE; count -= ::STRIDE, at += ::STRIDE)
    sum = ::taken(at, sum);
  for (; count > 0; --count, ++at)
    sum = sum >> ::BITS ^ ::TABLES.rows[0][(sum ^ *at) & ::LOW];
  return ~sum;
}
