// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.sheet.hpp"

namespace PIXELS::COMPOSITE {

struct Pile {
  Stack sheets, flat;
};

struct Flat {
  struct Piles {
    Pile below, above;
  };
  Map<Whole, Piles> tiles;
};

auto quick(Flat &flat, const PICTURE::Picture &picture, Whole tile)
  -> PICTURE::Tile;

}  // namespace PIXELS::COMPOSITE
