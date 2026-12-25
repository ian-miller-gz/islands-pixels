// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "viewport.hpp"

namespace {
using namespace PIXELS::VIEWPORT;

constexpr Float HALF = 0.5f;

auto settled(Float pan, Float corner, Float scale) -> Float {
  return (corner - std::round(corner - pan * scale)) / scale;
}

}  // namespace

auto PIXELS::VIEWPORT::pan(const Stand &stand, Span screen) -> Point {
  const Float half = ::HALF / scale(stand.step);
  return {stand.middle.x - screen.w * half, stand.middle.y - screen.h * half};
}

auto PIXELS::VIEWPORT::middle(Point pan, Span screen, Whole step) -> Point {
  const Float half = ::HALF / scale(step);
  return {pan.x + screen.w * half, pan.y + screen.h * half};
}

auto PIXELS::VIEWPORT::about(const Stand &stand, Point at, Whole step)
  -> Stand {
  if (step == stand.step) return {step, stand.middle, false};
  const Float by = scale(stand.step) / scale(step);
  return {
    step,
    {at.x + (stand.middle.x - at.x) * by, at.y + (stand.middle.y - at.y) * by},
    false};
}

auto PIXELS::VIEWPORT::settled(Point pan, Point corner, Whole step) -> Point {
  const Float by = scale(step);
  return {::settled(pan.x, corner.x, by), ::settled(pan.y, corner.y, by)};
}
