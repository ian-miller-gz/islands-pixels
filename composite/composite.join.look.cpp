// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>

#include "composite.join.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using COMPOSITE::Stack;

constexpr Integer ALPHA = COMPOSITE::JOIN::ROUNDING;
constexpr Integer COLOUR = ALPHA * PALETTE::WHOLE;

auto apart(Colour one, Colour other) -> Flag {
  const auto wide = [&](Channel mine, Channel theirs) {
    return std::abs(Integer(mine) * one.alpha - Integer(theirs) * other.alpha) >
           ::COLOUR;
  };
  return std::abs(Integer(one.alpha) - Integer(other.alpha)) > ::ALPHA ||
         wide(one.red, other.red) || wide(one.green, other.green) ||
         wide(one.blue, other.blue);
}

auto lying(const Tile &base, const Stack &over) -> Tile {
  Stack stack;
  if (base) stack.push_back({.tile = base});
  stack.insert(stack.end(), over.begin(), over.end());
  return COMPOSITE::laid(stack);
}

struct Pair {
  Tile old, now;
};

auto pixels(const Tile &tile) -> const Pixels & {
  static const Pixels CLEAR{};
  return tile ? *tile : CLEAR;
}

auto seen(const Pair &under, const Pair &shown) -> Flag {
  const Pixels &old = ::pixels(under.old), &now = ::pixels(under.now);
  const Pixels &before = ::pixels(shown.old), &after = ::pixels(shown.now);
  for (Whole place = 0; place < old.size(); ++place)
    if (before[place] != after[place] && ::apart(old[place], now[place]))
      return true;
  return false;
}

}  // namespace

auto PIXELS::COMPOSITE::JOIN::moved(
  const Work &work, Whole tile, const Stack &joined, const Tile &made) -> Flag {
  const Tile base = COMPOSITE::tile(work.before, tile, {0, work.from});
  if (!base) return false;
  const Pair under{
    ::lying(base, joined),
    ::lying(base, made ? Stack{{.tile = made}} : Stack{})};
  if (under.old == under.now || !::seen(under, under)) return false;
  const Stack above = stack(work.before, tile, {work.to + 1, LAYERS});
  return above.empty() ||
         ::seen(under, {::lying(under.old, above), ::lying(under.now, above)});
}
