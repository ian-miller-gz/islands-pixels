// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>

#include "tools.gradient.internal.hpp"

namespace {
using namespace PIXELS;
using TOOLS::PATTERN::SIDE;

using Lifts = std::array<Whole, SIDE * SIDE>;

auto lifted(TOOLS::PATTERN::Kind kind) -> Lifts {
  Lifts lifts{};
  const Whole last = TOOLS::PATTERN::levels(kind) - 1;
  for (Whole place = 0; place < lifts.size(); ++place)
    lifts[place] =
      last - TOOLS::PATTERN::rank(kind, place % SIDE, place / SIDE);
  return lifts;
}

auto shaded(const TOOLS::GRADIENT::Ramp &ramp) -> Vector<PICTURE::Colour> {
  const Whole ranks = TOOLS::PATTERN::levels(ramp.choice.pattern);
  Vector<PICTURE::Colour> shades;
  shades.reserve(ramp.colours.size() * ranks);
  for (const PICTURE::Colour colour : ramp.colours)
    shades.insert(shades.end(), ranks, colour);
  return shades;
}

}  // namespace

auto PIXELS::TOOLS::GRADIENT::tile(const Ramp &ramp, PICTURE::Cell corner)
  -> PICTURE::Tile {
  const Pull pull = pulled(ramp);
  const Lifts lifts = ::lifted(ramp.choice.pattern);
  const Vector<PICTURE::Colour> shades = ::shaded(ramp);
  auto made = std::make_shared<PICTURE::Pixels>();
  auto pixel = made->begin();
  for (Whole y = 0; y < PICTURE::SIDE; ++y) {
    const Levels levels = along(ramp, pull, {corner.x, corner.y + Integer(y)});
    const Whole *row = lifts.data() + y % SIDE * SIDE;
    for (Whole x = 0; x < PICTURE::SIDE; ++x)
      *pixel++ = shades[levels[x] + row[x % SIDE]];
  }
  return made;
}
