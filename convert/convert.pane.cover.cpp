// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "convert.pane.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using PANE::Axis;
using Part = std::int64_t;

constexpr Float HALF = 0.5f;

auto middle(const Axis &axis, Part place) -> REDUCE::Span {
  const Part at = (2 * place + 1) * axis.shown / (2 * axis.whole);
  return {std::min(Whole(at), axis.copy - 1), 1, 1, 1, 1};
}

auto spread(const Axis &axis, Part place) -> REDUCE::Span {
  const Part begin = place * axis.shown;
  const Part end = std::min(begin + axis.shown, axis.length);
  const Part from = begin / axis.whole, last = (end - 1) / axis.whole;
  const Part first = std::min((from + 1) * axis.whole, end) - begin;
  const Part rest = last == from ? 0 : end - last * axis.whole;
  return {
    Whole(from), Whole(last - from + 1), Whole(first), Whole(axis.whole),
    Whole(rest)};
}

}  // namespace

auto PIXELS::CONVERT::PANE::cover(const Axis &axis, Whole side) -> Cover {
  Cover cover{Whole(std::max<Integer>(axis.corner, 0)), {}};
  for (Whole at = cover.from; at < side; ++at) {
    const Part place = Part(at) - axis.corner;
    if (place * axis.shown >= axis.length) break;
    cover.spans.push_back(
      axis.shown < axis.whole ? ::middle(axis, place) : ::spread(axis, place));
  }
  return cover;
}

auto PIXELS::CONVERT::PANE::corner(Float middle, Whole step, Whole side)
  -> Integer {
  return Integer(
    std::lround(Float(side) * ::HALF - middle * VIEWPORT::scale(step)));
}
