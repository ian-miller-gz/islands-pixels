// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "../palette.hpp"
#include "picture.grid.hpp"

namespace PIXELS::PICTURE {

using Colour = PALETTE::Colour;
using Channel = PALETTE::Channel;

using Pixels = std::array<Colour, SIDE * SIDE>;

using Tile = std::shared_ptr<const Pixels>;

struct Tiles {
  Size size;
  std::shared_ptr<const Vector<Tile>> table;
};

struct Patch {
  Whole tile = 0;
  Tile laid;
};

auto at(const Tiles &tiles, Whole tile) -> const Tile &;

auto colour(const Tiles &tiles, Cell cell) -> Colour;

auto with(const Tiles &tiles, const Vector<Patch> &patches) -> Tiles;

auto tile(const Pixels &pixels) -> Tile;

auto tile(Colour colour) -> Tile;

auto filled(Size size, Colour colour) -> Tiles;
auto tiles(Size size, const Vector<Colour> &colours) -> Tiles;

auto regathered(const Tiles &tiles, Cell from, Whole across, Whole tile)
  -> Tile;

auto cut(const Tile &tile, Size size, Whole place) -> Tile;

auto over(Colour top, Colour under) -> Colour;

auto lay(const Tile &under, const Rows &rows, Colour colour, Flag erase)
  -> Tile;

auto lay(const Tile &under, const Rows &rows, const Tile &colours, Flag erase)
  -> Tile;

}  // namespace PIXELS::PICTURE
