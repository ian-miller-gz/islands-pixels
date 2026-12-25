// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>

#include "tools.select.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::TOOLS::SELECT;
using PICTURE::Cell;

struct Side {
  Integer at = 0;
  Whole wide = 1;
};

struct Lines {
  Integer first = 0, apart = 1;
};

auto cornered(Integer at, const Lines &lines) -> Integer {
  return lines.first +
         PICTURE::floored(at - lines.first, lines.apart) * lines.apart;
}

auto snapped(Integer from, Integer to, const Lines &lines) -> Side {
  const Integer near = ::cornered(std::min(from, to), lines);
  const Integer far = ::cornered(std::max(from, to), lines);
  return {near, Whole(far + lines.apart - near)};
}

auto hung(Integer hand, Whole wide, const Rule &rule, const Lines &lines)
  -> Side {
  if (rule.snapped) return {::cornered(hand, lines), wide};
  return {rule.centred ? hand - (Integer(wide) - 1) / 2 : hand, wide};
}

auto pulled(Integer from, Integer to, Integer reach, Flag centred) -> Side {
  if (centred) return {from - reach, Whole(2 * reach + 1)};
  return {to < from ? from - reach : from, Whole(reach + 1)};
}

auto plain(Cell from, Cell to, const Rule &rule) -> Box {
  Integer across = std::abs(to.x - from.x), down = std::abs(to.y - from.y);
  if (rule.square) across = down = std::max(across, down);
  const auto [x, w] = ::pulled(from.x, to.x, across, rule.centred);
  const auto [y, h] = ::pulled(from.y, to.y, down, rule.centred);
  return {x, y, w, h};
}

}  // namespace

auto PIXELS::TOOLS::SELECT::held(Cell cell, PICTURE::Size picture) -> Cell {
  return {
    std::clamp(cell.x, -BEYOND, Integer(picture.w) - 1 + BEYOND),
    std::clamp(cell.y, -BEYOND, Integer(picture.h) - 1 + BEYOND)};
}

auto PIXELS::TOOLS::SELECT::box(Cell from, Cell to, const Rule &rule) -> Box {
  const auto &[w, h, left, top] = rule.lattice;
  const Lines across{Integer(left), std::max<Integer>(Integer(w), 1)};
  const Lines down{Integer(top), std::max<Integer>(Integer(h), 1)};
  if (!rule.fixed && !rule.snapped) return ::plain(from, to, rule);
  const Side x = rule.fixed ? ::hung(to.x, rule.size.w, rule, across)
                            : ::snapped(from.x, to.x, across);
  const Side y = rule.fixed ? ::hung(to.y, rule.size.h, rule, down)
                            : ::snapped(from.y, to.y, down);
  return {x.at, y.at, x.wide, y.wide};
}
