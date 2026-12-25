// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>

#include "tools.brush.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using TOOLS::BRUSH::Path;

constexpr Whole KEPT = 2;

struct Walk {
  Vector<Run> runs;
  Vector<Whole> touched;
};

auto apart(Cell one, Cell other) -> Cell {
  return {std::abs(one.x - other.x), std::abs(one.y - other.y)};
}

auto beside(Cell one, Cell other) -> Flag {
  const auto [x, y] = ::apart(one, other);
  return x + y == 1;
}

auto cornered(const Path &path, Cell next) -> Flag {
  if (!path.corner || path.tip.size != 1 || !path.fresh) return false;
  if (path.last.size() < ::KEPT) return false;
  const Cell &first = path.last.front(), &middle = path.last.back();
  return ::beside(first, middle) && ::beside(middle, next) &&
         ::apart(first, next) == Cell{1, 1};
}

void stepped(Path &path, Walk &walk, Cell next) {
  if (::cornered(path, next)) {
    take(path.mask, walk.runs, path.last.back(), walk.touched);
    path.last.pop_back();
  }
  path.fresh = put(path.mask, walk.runs, next, walk.touched) > 0;
  path.last.push_back(next);
  if (path.last.size() > ::KEPT) path.last.erase(path.last.begin());
}

void walked(Path &path, Walk &walk, Cell to) {
  if (path.last.empty()) ::stepped(path, walk, to);
  for (const Cell cell : line(path.last.back(), to))
    if (cell != path.last.back()) ::stepped(path, walk, cell);
}

}  // namespace

auto PIXELS::TOOLS::BRUSH::along(Path &path, Point to) -> Vector<Whole> {
  Walk walk{runs(path.tip), {}};
  ::walked(path, walk, seat(to, path.tip.size));
  return walk.touched;
}

auto PIXELS::TOOLS::BRUSH::straight(Path &path, Point from, Point to)
  -> Vector<Whole> {
  Walk walk{runs(path.tip), {}};
  for (const auto &[tile, rows] : path.mask.tiles) walk.touched.push_back(tile);
  path.mask.tiles.clear();
  path.last.clear();
  ::walked(path, walk, seat(from, path.tip.size));
  ::walked(path, walk, seat(to, path.tip.size));
  return walk.touched;
}
