// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "tools.shape.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using TOOLS::SHAPE::Band;
using TOOLS::SHAPE::FAR;
using TOOLS::SHAPE::Span;

auto first(Integer count) -> Row {
  return count >= Integer(SIDE) ? ~Row{0} : (Row{1} << count) - 1;
}

auto bits(const Span &span, Integer west) -> Row {
  const auto place = [west](Integer at) {
    return std::clamp<Integer>(at - west, 0, SIDE);
  };
  return ::first(place(span.to)) & ~::first(place(span.from));
}

auto laid(const Vector<Band> &bands, Integer north, Cell corner) -> Rows {
  Rows rows{};
  for (Whole y = 0; y < SIDE; ++y) {
    const Integer at = corner.y + Integer(y) - north;
    if (at < 0 || at >= Integer(bands.size())) continue;
    const auto &[whole, hole] = bands[Whole(at)];
    rows[y] = ::bits(whole, corner.x) & ~::bits(hole, corner.x);
  }
  return rows;
}

auto common(const Vector<Band> &bands, Integer north, Integer at) -> Span {
  Span all{-2 * FAR, 2 * FAR};
  for (Integer y = at - north; y < at - north + Integer(SIDE); ++y) {
    if (y < 0 || y >= Integer(bands.size())) return {};
    const auto &[whole, hole] = bands[Whole(y)];
    if (hole.from < hole.to) return {};
    all = {std::max(all.from, whole.from), std::min(all.to, whole.to)};
  }
  return all;
}

auto reached(const Vector<Band> &bands, Integer north) -> Window {
  Span all = bands.empty() ? Span{} : bands.front().whole;
  for (const Band &band : bands) {
    all.from = std::min(all.from, band.whole.from);
    all.to = std::max(all.to, band.whole.to);
  }
  return {{all.from, north}, {all.to, north + Integer(bands.size())}};
}

}  // namespace

auto PIXELS::TOOLS::SHAPE::masked(
  const Vector<Band> &bands, Integer north, Size size) -> Mask {
  Mask mask{size, {}};
  Integer row = -1;
  Span whole;
  for (const Whole tile : met(size, ::reached(bands, north))) {
    const Cell at = corner(size, tile);
    if (std::exchange(row, at.y) != at.y) whole = ::common(bands, north, at.y);
    const Flag inner = whole.from <= at.x && at.x + Integer(SIDE) <= whole.to;
    put(mask, tile, inner ? FULL : ::laid(bands, north, at));
  }
  return mask;
}

auto PIXELS::TOOLS::SHAPE::mask(const Line &line, Size size) -> Mask {
  const Integer half = (Integer(line.size) - 1) / 2;
  const Vector<Run> tip = runs({line.size, true});
  Vector<Band> bands(size.h, Band{{2 * FAR, -2 * FAR}, {}});
  for (const Cell cell : cells(line))
    for (const Run &run : tip) {
      const Integer y = cell.y - half + run.from.y;
      const Integer x = cell.x - half + run.from.x;
      if (y < 0 || y >= Integer(size.h)) continue;
      Span &span = bands[Whole(y)].whole;
      span.from = std::min(span.from, x);
      span.to = std::max(span.to, x + Integer(run.wide));
    }
  return masked(bands, 0, size);
}
