// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.mask.internal.hpp"
#include "picture.tiles.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

constexpr Integer STEP = SIDE;
constexpr Colour OPAQUE = {0, 0, 0, PALETTE::WHOLE};

void copied(const Pixels &source, Cell by, Pixels &made) {
  const Integer west = std::max<Integer>(by.x, 0);
  const Integer wide = ::STEP - std::max(by.x, -by.x);
  const Integer north = std::max<Integer>(by.y, 0);
  const Integer south = std::min(::STEP, ::STEP + by.y);
  for (Integer y = north; y < south; ++y)
    std::copy_n(
      source.begin() + (y - by.y) * ::STEP + west - by.x, wide,
      made.begin() + y * ::STEP + west);
}

auto lying(Cell from, Whole across, Whole tile) -> Cell {
  const Cell lies = corner({across * SIDE, SIDE}, tile);
  return {from.x + lies.x, from.y + lies.y};
}

}  // namespace

auto PIXELS::PICTURE::gathered(const Tiles &tiles, Cell from) -> Tile {
  if (from.x % ::STEP == 0 && from.y % ::STEP == 0) {
    const Whole place = seat(tiles.size, from);
    return place == NONE ? nullptr : at(tiles, place);
  }
  std::shared_ptr<Pixels> made;
  const Window window{from, {from.x + ::STEP, from.y + ::STEP}};
  for (const Whole tile : met(tiles.size, window)) {
    const Tile &held = at(tiles, tile);
    if (!held) continue;
    if (!made) made = std::make_shared<Pixels>();
    const Cell lies = corner(tiles.size, tile);
    ::copied(*held, {lies.x - from.x, lies.y - from.y}, *made);
  }
  return made ? shared(std::move(made)) : nullptr;
}

auto PIXELS::PICTURE::regathered(
  const Tiles &tiles, Cell from, Whole across, Whole tile) -> Tile {
  return gathered(tiles, ::lying(from, across, tile));
}

auto PIXELS::PICTURE::regathered(
  const Mask &mask, Cell from, Whole across, Whole tile) -> Rows {
  return gathered(mask, ::lying(from, across, tile));
}

auto PIXELS::PICTURE::cut(const Tile &tile, Size size, Whole place) -> Tile {
  Rows beyond = inside(size, place);
  if (!tile || beyond == FULL) return tile;
  for (Row &row : beyond) row = ~row;
  return lay(tile, beyond, ::OPAQUE, true);
}
