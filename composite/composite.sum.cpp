// SPDX-License-Identifier: AGPL-3.0-or-later
#include "composite.sum.hpp"

#include <algorithm>

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto near(Whole value, Whole by) -> Whole { return (value + by / 2) / by; }

}  // namespace

void PIXELS::COMPOSITE::add(
  Sum &sum, const Tile &tile, Cell corner, const Window &window) {
  const Integer side = SIDE;
  const Integer west = std::max<Integer>(window.from.x - corner.x, 0);
  const Integer east = std::min(window.to.x - corner.x, side);
  const Integer south = std::min(window.to.y - corner.y, side);
  for (Integer y = std::max<Integer>(window.from.y - corner.y, 0); y < south;
       ++y)
    for (Integer x = west; x < east; ++x) {
      const Colour &one = (*tile)[Whole(y * side + x)];
      sum.red += Whole(one.red) * one.alpha;
      sum.green += Whole(one.green) * one.alpha;
      sum.blue += Whole(one.blue) * one.alpha;
      sum.alpha += one.alpha;
    }
}

auto PIXELS::COMPOSITE::mean(const Sum &sum, const Window &window) -> Colour {
  const Whole count =
    Whole(window.to.x - window.from.x) * Whole(window.to.y - window.from.y);
  const Channel alpha = Channel(::near(sum.alpha, count));
  if (alpha == 0) return {};
  const auto channel = [&](Whole value) {
    return Channel(::near(value, sum.alpha));
  };
  return {channel(sum.red), channel(sum.green), channel(sum.blue), alpha};
}
