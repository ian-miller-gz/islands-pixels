// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>

#include "tools.shape.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::TOOLS::SHAPE;
using PICTURE::Cell;

struct Pitch {
  Integer most = 0, run = 0;
};
constexpr Integer THOUSAND = 1000;
constexpr Pitch PITCHES[] = {{236, 0}, {721, 2}, {THOUSAND, 1}};

auto pitched(Integer longer, Integer shorter) -> Integer {
  return std::ranges::find_if(
           ::PITCHES,
           [&](const Pitch &pitch) {
             return shorter * ::THOUSAND <= longer * pitch.most;
           })
    ->run;
}

auto counted(Integer longer, Integer run) -> Integer {
  if (run == 0) return longer + 1;
  return std::max<Integer>((longer + 1) / run, 1) * run;
}

auto evened(Cell from, Cell pull, Flag centred) -> Vector<Cell> {
  const Integer across = std::abs(pull.x), down = std::abs(pull.y);
  const Flag wide = across >= down;
  const Integer longer = std::max(across, down);
  const Integer run = ::pitched(longer, std::min(across, down));
  const Integer before = centred ? longer : 0;
  const auto aside = [run](Integer at) { return run == 0 ? 0 : at / run; };
  Vector<Cell> cells;
  for (Integer at = 0; at < ::counted(longer + before, run); ++at) {
    const Integer far = at - before, off = aside(at) - aside(before);
    const Integer x = wide ? far : off, y = wide ? off : far;
    cells.push_back(
      {from.x + (pull.x < 0 ? -x : x), from.y + (pull.y < 0 ? -y : y)});
  }
  return cells;
}

auto pulled(const Line &line) -> Cell {
  const Cell from = held(line.from), to = held(line.to);
  const Cell pull{to.x - from.x, to.y - from.y};
  if (!line.rule.centred) return pull;
  const Integer x = FAR - std::abs(from.x), y = FAR - std::abs(from.y);
  return {std::clamp(pull.x, -x, x), std::clamp(pull.y, -y, y)};
}

}  // namespace

auto PIXELS::TOOLS::SHAPE::cells(const Line &line) -> Vector<Cell> {
  const Cell from = held(line.from), pull = ::pulled(line);
  if (line.rule.even) return ::evened(from, pull, line.rule.centred);
  const Cell to{from.x + pull.x, from.y + pull.y};
  if (!line.rule.centred) return PICTURE::line(from, to);
  return PICTURE::line({from.x - pull.x, from.y - pull.y}, to);
}

auto PIXELS::TOOLS::SHAPE::extent(const Line &line) -> Box {
  const Vector<Cell> way = cells(line);
  const auto [west, east] = std::minmax(way.front().x, way.back().x);
  const auto [north, south] = std::minmax(way.front().y, way.back().y);
  const Integer half = (Integer(line.size) - 1) / 2;
  return {
    west - half, north - half, Whole(east - west) + line.size,
    Whole(south - north) + line.size};
}
