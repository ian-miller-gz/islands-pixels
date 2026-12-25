// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::COMPOSITE {

constexpr Whole HALVES = 4;

struct Halves {
  std::array<Vector<PICTURE::Colour>, HALVES> pictures;
};

auto halves(
  const PICTURE::Tile &tile, PICTURE::Size inside, Whole times = HALVES)
  -> Halves;

auto halved(PICTURE::Size size, Whole times) -> PICTURE::Size;

}  // namespace PIXELS::COMPOSITE
