// SPDX-License-Identifier: AGPL-3.0-or-later
#include "viewport.grid.hpp"

#include <algorithm>

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWPORT;

auto wide(Whole side, Whole step) -> Flag {
  return Float(side) * scale(step) >= Float(GRID::LEAST);
}

auto counted(Whole length, Whole side, Whole first) -> Whole {
  const Whole from = first == 0 ? side : first;
  return from < length ? (length - 1 - from) / side + 1 : 0;
}

}  // namespace

auto PIXELS::VIEWPORT::GRID::pixels(Whole step) -> Flag {
  return ::wide(1, step);
}

auto PIXELS::VIEWPORT::GRID::cells(const PICTURE::Lattice &cell, Whole step)
  -> Flag {
  return ::wide(cell.w, step) && ::wide(cell.h, step);
}

auto PIXELS::VIEWPORT::GRID::lines(Size picture, const PICTURE::Lattice &cell)
  -> Count {
  const auto [w, h, x, y] = held(cell);
  return {::counted(picture.w, w, x), ::counted(picture.h, h, y)};
}

auto PIXELS::VIEWPORT::GRID::held(PICTURE::Lattice cell) -> PICTURE::Lattice {
  const Whole w = std::clamp(cell.w, Whole{1}, PICTURE::MOST);
  const Whole h = std::clamp(cell.h, Whole{1}, PICTURE::MOST);
  return {w, h, cell.x % w, cell.y % h};
}
