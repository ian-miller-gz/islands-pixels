// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.gradient.internal.hpp"

using namespace PIXELS;
using PICTURE::Cell;

auto PIXELS::TOOLS::GRADIENT::less(Cell one, Cell other) -> Cell {
  return {one.x - other.x, one.y - other.y};
}

auto PIXELS::TOOLS::GRADIENT::product(Cell one, Cell other) -> Wide {
  return Wide(one.x) * other.x + Wide(one.y) * other.y;
}

auto PIXELS::TOOLS::GRADIENT::pulled(const Ramp &ramp) -> Pull {
  const Cell way = less(ramp.ends.to, ramp.ends.from);
  const Whole ranks = PATTERN::levels(ramp.choice.pattern);
  const Wide square = product(way, way);
  const Wide levels = Wide((ramp.colours.size() - 1) * ranks + 1);
  if (square == 0) return {way, square, levels};
  return {way, square, levels, Exact(levels) / std::sqrt(Exact(square))};
}

auto PIXELS::TOOLS::GRADIENT::rooted(const Pull &pull, Wide distance) -> Wide {
  if (distance >= pull.square) return pull.levels - 1;
  const Wide square = distance * pull.levels * pull.levels;
  Wide root = Wide(std::sqrt(Exact(distance)) * pull.scale);
  while (root * root * pull.square > square) --root;
  while ((root + 1) * (root + 1) * pull.square <= square) ++root;
  return root;
}

auto PIXELS::TOOLS::GRADIENT::level(const Ramp &ramp, Cell cell) -> Whole {
  const Pull pull = pulled(ramp);
  const Cell apart = less(cell, ramp.ends.from);
  if (pull.square == 0) return 0;
  if (ramp.choice.form == RADIAL)
    return Whole(rooted(pull, product(apart, apart)));
  const Wide level = product(apart, pull.way) * pull.levels / pull.square;
  return Whole(std::clamp<Wide>(level, 0, pull.levels - 1));
}
