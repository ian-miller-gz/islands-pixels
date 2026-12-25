// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.select.hpp"
#include "tools.shape.hpp"

namespace {
using namespace PIXELS;
using PICTURE::Cell;
using PICTURE::Row;
using PICTURE::SIDE;

auto first(Integer count) -> Row {
  return count >= Integer(SIDE) ? ~Row{0} : (Row{1} << count) - 1;
}

auto cut(const PICTURE::Window &window, Cell corner) -> PICTURE::Rows {
  const auto &[from, to] = window;
  const Row across = ::first(to.x - corner.x) &
                     ~::first(std::max<Integer>(from.x - corner.x, 0));
  const Integer north = std::max<Integer>(from.y - corner.y, 0);
  const Integer south = std::min<Integer>(to.y - corner.y, SIDE);
  PICTURE::Rows rows{};
  std::fill(rows.begin() + north, rows.begin() + south, across);
  return rows;
}

}  // namespace

auto PIXELS::TOOLS::SELECT::rectangle(const Box &box, PICTURE::Size size)
  -> PICTURE::Mask {
  const Integer east = box.x + Integer(box.w), south = box.y + Integer(box.h);
  const PICTURE::Window window{
    {std::max<Integer>(box.x, 0), std::max<Integer>(box.y, 0)},
    {std::min(east, Integer(size.w)), std::min(south, Integer(size.h))}};
  const Vector<Whole> tiles = PICTURE::met(size, window);
  PICTURE::Mask mask{size, {}};
  mask.tiles.reserve(tiles.size());
  for (const Whole tile : tiles)
    mask.tiles.emplace(tile, ::cut(window, PICTURE::corner(size, tile)));
  return mask;
}

auto PIXELS::TOOLS::SELECT::ellipse(const Box &box, PICTURE::Size size)
  -> PICTURE::Mask {
  return SHAPE::mask(
    SHAPE::Ellipse{{box.x, box.y, box.w, box.h}, {.filled = true}}, size);
}
