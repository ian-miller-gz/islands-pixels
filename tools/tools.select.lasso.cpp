// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.select.hpp"

using namespace PIXELS;
using PICTURE::Cell;

auto PIXELS::TOOLS::SELECT::box(const Path &path) -> Box {
  if (path.cells.empty()) return {};
  const auto [west, east] = std::ranges::minmax(path.cells, {}, &Cell::x);
  const auto [north, south] = std::ranges::minmax(path.cells, {}, &Cell::y);
  return {
    west.x, north.y, Whole(east.x - west.x) + 1, Whole(south.y - north.y) + 1};
}

auto PIXELS::TOOLS::SELECT::along(Path &path, Cell to) -> Whole {
  Vector<Cell> &cells = path.cells;
  const Whole before = cells.size();
  if (cells.empty())
    cells.push_back(to);
  else if (cells.back() != to) {
    const Vector<Cell> line = PICTURE::line(cells.back(), to);
    cells.insert(cells.end(), line.begin() + 1, line.end());
  }
  return cells.size() - before;
}

auto PIXELS::TOOLS::SELECT::closed(const Path &path) -> Vector<Cell> {
  Vector<Cell> cells = path.cells;
  if (cells.empty()) return cells;
  const Vector<Cell> line = PICTURE::line(cells.back(), cells.front());
  cells.insert(cells.end(), line.begin(), line.end());
  return cells;
}

auto PIXELS::TOOLS::SELECT::traced(const Path &path, PICTURE::Size size)
  -> PICTURE::Mask {
  PICTURE::Mask mask{size, {}};
  Vector<PICTURE::Run> runs;
  Vector<Whole> touched;
  for (const Cell &cell : closed(path)) runs.push_back({cell, 1});
  PICTURE::put(mask, runs, {}, touched);
  return mask;
}

auto PIXELS::TOOLS::SELECT::lasso(const Path &path, PICTURE::Size size)
  -> PICTURE::Mask {
  return PICTURE::enclosed(closed(path), size);
}
