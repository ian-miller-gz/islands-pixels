// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.gradient.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::TOOLS::GRADIENT;
using PICTURE::Cell;

constexpr Exact HALF = 0.5;

void linear(const Pull &pull, Cell apart, Levels &levels) {
  const Exact by = 1.0 / Exact(pull.square), last = Exact(pull.levels - 1);
  const Exact step = Exact(pull.way.x * pull.levels);
  Exact sum = Exact(product(apart, pull.way) * pull.levels) + ::HALF;
  for (Level &level : levels) {
    level = Level(std::clamp(sum * by, 0.0, last));
    sum += step;
  }
}

void radial(const Pull &pull, Cell apart, Levels &levels) {
  for (Level &level : levels) {
    level = Level(rooted(pull, product(apart, apart)));
    ++apart.x;
  }
}

constexpr void (*FORMS[])(const Pull &, Cell, Levels &) = {::linear, ::radial};

}  // namespace

auto PIXELS::TOOLS::GRADIENT::along(
  const Ramp &ramp, const Pull &pull, Cell from) -> Levels {
  Levels levels{};
  if (pull.square > 0)
    ::FORMS[ramp.choice.form](pull, less(from, ramp.ends.from), levels);
  return levels;
}
