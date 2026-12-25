// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "picture.grid.hpp"

namespace {
using namespace PIXELS;

constexpr Integer STEP = PICTURE::SIDE;

auto counted(Whole side) -> Whole {
  return (side + PICTURE::SIDE - 1) / PICTURE::SIDE;
}

auto held(Integer value, Whole most) -> Integer {
  return std::clamp<Integer>(value, 0, Integer(most));
}

}  // namespace

auto PIXELS::PICTURE::floored(Integer value, Integer by) -> Integer {
  return value / by - (value % by < 0 ? 1 : 0);
}

auto PIXELS::PICTURE::across(Size size) -> Whole { return ::counted(size.w); }

auto PIXELS::PICTURE::tiles(Size size) -> Whole {
  return ::counted(size.w) * ::counted(size.h);
}

auto PIXELS::PICTURE::seat(Size size, Cell cell) -> Whole {
  if (cell.x < 0 || cell.y < 0) return NONE;
  const Whole x = Whole(cell.x), y = Whole(cell.y);
  if (x >= size.w || y >= size.h) return NONE;
  return y / SIDE * across(size) + x / SIDE;
}

auto PIXELS::PICTURE::corner(Size size, Whole tile) -> Cell {
  const Whole row = std::max<Whole>(across(size), 1);
  return {Integer(tile % row) * ::STEP, Integer(tile / row) * ::STEP};
}

auto PIXELS::PICTURE::met(Size size, const Window &window) -> Vector<Whole> {
  const Integer west = ::held(window.from.x, size.w) / ::STEP;
  const Integer east = ::held(window.to.x, size.w);
  const Integer north = ::held(window.from.y, size.h) / ::STEP;
  const Integer south = ::held(window.to.y, size.h);
  Vector<Whole> reached;
  if (
    window.from.x >= std::min(window.to.x, Integer(size.w)) ||
    window.from.y >= std::min(window.to.y, Integer(size.h)))
    return reached;
  for (Integer y = north; y * ::STEP < south; ++y)
    for (Integer x = west; x * ::STEP < east; ++x)
      reached.push_back(Whole(y) * across(size) + Whole(x));
  return reached;
}

auto PIXELS::PICTURE::window(Size size) -> Window {
  return {{0, 0}, {Integer(size.w), Integer(size.h)}};
}

auto PIXELS::PICTURE::inside(Size size, Whole tile) -> Rows {
  Rows rows{};
  const Cell at = corner(size, tile);
  const Integer wide = Integer(size.w) - at.x, deep = Integer(size.h) - at.y;
  if (wide <= 0) return rows;
  const Row row = wide >= ::STEP ? ~Row{0} : (Row{1} << wide) - 1;
  for (Integer y = 0; y < std::min(deep, ::STEP); ++y) rows[Whole(y)] = row;
  return rows;
}
