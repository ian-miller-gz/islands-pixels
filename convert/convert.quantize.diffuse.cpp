// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "convert.quantize.match.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT::QUANTIZE;
using PALETTE::LIGHT::Light;

constexpr Float NEXT = 7.0f / 16, BEHIND = 3.0f / 16, UNDER = 5.0f / 16;
constexpr Float AHEAD = 1.0f / 16;

void spill(Matching &matching, Whole place, Whole seat, Flag back) {
  const PICTURE::Colour pixel = matching.source->pixels[place];
  if (pixel.alpha == 0) return;
  Owed &here = matching.here, &below = matching.below;
  const Light sum =
    held(with(PALETTE::LIGHT::light(pixel), here[seat], matching.strength));
  const Whole at = nearest(matching, sum);
  wear(matching, place, at);
  const Light missed = with(sum, matching.lights[at], -1.0f);
  const Whole ahead = back ? seat - 1 : seat + 1;
  const Whole behind = back ? seat + 1 : seat - 1;
  here[ahead] = with(here[ahead], missed, ::NEXT);
  below[behind] = with(below[behind], missed, ::BEHIND);
  below[seat] = with(below[seat], missed, ::UNDER);
  below[ahead] = with(below[ahead], missed, ::AHEAD);
}

}  // namespace

void PIXELS::CONVERT::QUANTIZE::diffused(Matching &matching) {
  const Whole w = matching.source->w, first = matching.row * w;
  const Flag back = matching.row % 2 != 0;
  matching.here.resize(w + 2);
  matching.below.assign(w + 2, {});
  for (Whole step = 0; step < w; ++step) {
    const Whole x = back ? w - 1 - step : step;
    ::spill(matching, first + x, x + 1, back);
  }
  std::swap(matching.here, matching.below);
}
