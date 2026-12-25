// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "../palette.hpp"
#include "../picture.hpp"

namespace PIXELS::TOOLS::WORN {

constexpr Whole ROOM = 4 * PALETTE::MOST;

struct Tally {
  Word colour = 0;
  Whole count = 0;
};

struct Work {
  Vector<PICTURE::Tiles> layers;
  Whole layer = 0, tile = 0;
  PICTURE::Tile held;
  Whole times = 0;
  std::array<Tally, ROOM> table = {};
  Whole colours = 0;
};

auto begin(const PICTURE::Picture &picture) -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto over(const Work &work) -> Flag;

auto done(const Work &work) -> Vector<PALETTE::Swatch>;

}  // namespace PIXELS::TOOLS::WORN
