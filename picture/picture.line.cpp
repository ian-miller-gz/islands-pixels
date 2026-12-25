// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "picture.runs.hpp"

namespace {
using namespace PIXELS;

auto distance(Integer from, Integer to) -> Integer {
  return std::max(from - to, to - from);
}

}  // namespace

auto PIXELS::PICTURE::line(Cell from, Cell to) -> Vector<Cell> {
  const Integer steps =
    std::max(::distance(from.x, to.x), ::distance(from.y, to.y));
  const auto along = [steps](Integer step, Integer one, Integer other) {
    if (steps == 0) return one;
    return one + floored(2 * step * (other - one) + steps, 2 * steps);
  };
  Vector<Cell> cells;
  cells.reserve(Whole(steps) + 1);
  for (Integer step = 0; step <= steps; ++step)
    cells.push_back({along(step, from.x, to.x), along(step, from.y, to.y)});
  return cells;
}
