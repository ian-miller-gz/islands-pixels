// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>
#include <cmath>
#include <iterator>

#include "viewport.hpp"

namespace {
using namespace PIXELS::VIEWPORT;

constexpr Integer LAST = std::size(STEPS) - 1;

auto held(Whole step) -> const Step & {
  return STEPS[std::min(step, Whole(::LAST))];
}

auto holds(const Step &step, Whole side, Float room) -> Flag {
  return Float(side * step.up) <= room * Float(step.down);
}

}  // namespace

auto PIXELS::VIEWPORT::scale(Whole step) -> Float {
  const Step &one = ::held(step);
  return Float(one.up) / Float(one.down);
}

auto PIXELS::VIEWPORT::halves(Whole step) -> Whole {
  return Whole(std::countr_zero(::held(step).down));
}

auto PIXELS::VIEWPORT::stepped(Whole step, Integer turns) -> Whole {
  const Integer from = Integer(std::min(step, Whole(::LAST)));
  return Whole(from + std::clamp(turns, -from, ::LAST - from));
}

auto PIXELS::VIEWPORT::notched(Float &sum, Float turn) -> Integer {
  if (sum * turn < 0.0f) sum = 0.0f;
  sum += turn;
  const Float notches = std::trunc(sum);
  sum -= notches;
  return Integer(notches);
}

auto PIXELS::VIEWPORT::placed(const Step &step) -> Whole {
  const auto at = std::ranges::find(STEPS, step);
  return at == std::end(STEPS) ? NONE : Whole(at - std::begin(STEPS));
}

auto PIXELS::VIEWPORT::fit(Size picture, Span screen) -> Whole {
  Whole step = std::size(STEPS) - 1;
  while (step > 0 && !(::holds(STEPS[step], picture.w, screen.w) &&
                       ::holds(STEPS[step], picture.h, screen.h)))
    --step;
  return step;
}
