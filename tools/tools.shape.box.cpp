// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>

#include "tools.shape.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::TOOLS::SHAPE;

struct Pull {
  Integer from = 0, way = 1, reach = 0, room = 0;
};

auto pulled(Integer from, Integer to, Flag centred) -> Pull {
  const Integer way = to < from ? -1 : 1;
  const Integer room = FAR - (centred ? std::abs(from) : way * from);
  return {from, way, std::min(std::abs(to - from), room), room};
}

struct Side {
  Integer at = 0;
  Whole wide = 1;
};

auto sided(const Pull &pull, Integer reach, Flag centred) -> Side {
  if (centred) return {pull.from - reach, Whole(2 * reach + 1)};
  return {pull.way < 0 ? pull.from - reach : pull.from, Whole(reach + 1)};
}

}  // namespace

auto PIXELS::TOOLS::SHAPE::held(PICTURE::Cell cell) -> PICTURE::Cell {
  return {std::clamp(cell.x, -FAR, FAR), std::clamp(cell.y, -FAR, FAR)};
}

auto PIXELS::TOOLS::SHAPE::box(PICTURE::Cell from, PICTURE::Cell to, Rule rule)
  -> Box {
  const PICTURE::Cell one = held(from), other = held(to);
  const Pull across = ::pulled(one.x, other.x, rule.centred);
  const Pull down = ::pulled(one.y, other.y, rule.centred);
  const Integer longer = std::min(
    std::max(across.reach, down.reach), std::min(across.room, down.room));
  const auto [x, w] =
    ::sided(across, rule.even ? longer : across.reach, rule.centred);
  const auto [y, h] =
    ::sided(down, rule.even ? longer : down.reach, rule.centred);
  return {x, y, w, h};
}
