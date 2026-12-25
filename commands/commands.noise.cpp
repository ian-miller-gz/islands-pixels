// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdint>

#include "commands.noise.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

constexpr Whole OWN = 1024;
constexpr std::uint64_t FACTOR = 0xd1342543de82ef95, STEP = 0x9e3779b97f4a7c15;
constexpr Whole RED = 56, GREEN = 48, BLUE = 40, ALPHA = 32;

auto filled(std::uint64_t seed, Flag sheer) -> Tile {
  Pixels pixels;
  for (Colour &pixel : pixels) {
    seed = seed * ::FACTOR + ::STEP;
    const Channel alpha = Channel(seed >> ::ALPHA);
    pixel = {
      Channel(seed >> ::RED), Channel(seed >> ::GREEN), Channel(seed >> ::BLUE),
      sheer ? std::max<Channel>(alpha, 1) : PALETTE::WHOLE};
  }
  return tile(pixels);
}

auto cut(const Tile &whole, const Rows &inside) -> Tile {
  return inside == FULL ? whole : lay(nullptr, inside, whole, false);
}

}  // namespace

auto PIXELS::COMMANDS::noise(PICTURE::Size size, Whole seed, Flag sheer)
  -> Tiles {
  const Flag own = size.w <= ::OWN && size.h <= ::OWN;
  const Whole most = tiles(size), first = seed * TILES;
  const Tile shared = ::filled(first, sheer);
  Vector<Patch> patches;
  for (Whole tile = 0; tile < most; ++tile)
    patches.push_back(
      {tile,
       ::cut(
         own ? ::filled(first + tile, sheer) : shared, inside(size, tile))});
  return with({size, nullptr}, patches);
}
