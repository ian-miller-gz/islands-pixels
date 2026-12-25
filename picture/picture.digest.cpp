// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>
#include <tuple>

#include "picture.digest.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

constexpr Whole DEEP = sizeof(Colour);
using Line = std::array<Byte, SIDE>;

auto lined(Row row) -> Line {
  Line line{};
  for (Whole x = 0; x < SIDE; ++x)
    line[x] =
      (row >> x & 1) != 0 ? std::bit_cast<Byte>(PALETTE::WHOLE) : Byte{};
  return line;
}

template <typename Summed>
auto rowed(Size size, Word sum, Summed summed) -> Word {
  for (Whole y = 0; y < size.h; ++y)
    for (Whole x = 0; x < size.w; x += SIDE)
      sum = summed(
        y / SIDE * across(size) + x / SIDE, y % SIDE,
        std::min(SIDE, size.w - x), sum);
  return sum;
}

auto digested(const Tiles &tiles, Word sum) -> Word {
  static constexpr std::array<Byte, SIDE * DEEP> CLEAR{};
  return ::rowed(
    tiles.size, sum, [&](Whole tile, Whole row, Whole wide, Word before) {
      const Tile &held = at(tiles, tile);
      const Byte *bytes = CLEAR.data();
      if (held)
        bytes = reinterpret_cast<const Byte *>(held->data() + row * SIDE);
      return checksum(bytes, wide * ::DEEP, before);
    });
}

auto placed(const Worn &worn) {
  const Colour &colour = worn.colour;
  return std::tuple(
    ~worn.count, colour.red, colour.green, colour.blue, colour.alpha);
}

}  // namespace

auto PIXELS::PICTURE::digest(const Picture &picture) -> Word {
  Word sum = 0;
  for (const Layer &layer : picture.layers) sum = ::digested(layer.tiles, sum);
  return sum;
}

auto PIXELS::PICTURE::digest(const Mask &mask) -> Word {
  return ::rowed(
    mask.size, 0, [&](Whole tile, Whole row, Whole wide, Word before) {
      const auto found = mask.tiles.find(tile);
      const Row held = found == mask.tiles.end() ? 0 : found->second[row];
      return checksum(::lined(held).data(), wide, before);
    });
}

auto PIXELS::PICTURE::worn(const Tile &tile) -> Vector<Worn> {
  Map<Word, Whole> counts;
  if (tile)
    for (const Colour &colour : *tile)
      if (colour.alpha != 0) ++counts[std::bit_cast<Word>(colour)];
  Vector<Worn> worn;
  for (const auto &[bytes, count] : counts)
    worn.push_back({std::bit_cast<Colour>(bytes), count});
  std::ranges::sort(worn, {}, ::placed);
  return worn;
}
