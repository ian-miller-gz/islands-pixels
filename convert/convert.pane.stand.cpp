// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "convert.pane.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using VIEWPORT::Point;
using VIEWPORT::Span;
using VIEWPORT::Stand;

constexpr Float HALF = 0.5f;

auto fitted(SIZE::Sides made, Whole side) -> Whole {
  return VIEWPORT::fit({made.w, made.h}, Span{Float(side), Float(side)});
}

auto smaller(SIZE::Sides to, Whole step, SIZE::Sides from, Whole stood)
  -> Flag {
  const Float now = VIEWPORT::scale(step), then = VIEWPORT::scale(stood);
  return Float(to.w) * now <= Float(from.w) * then &&
         Float(to.h) * now <= Float(from.h) * then;
}

}  // namespace

auto PIXELS::CONVERT::PANE::settled(
  const Stand &stand, SIZE::Sides made, Whole side) -> Stand {
  if (stand.fitted)
    return {
      ::fitted(made, side), {Float(made.w) * ::HALF, Float(made.h) * ::HALF}};
  return {stand.step, VIEWPORT::walled(stand.middle, {made.w, made.h}), false};
}

auto PIXELS::CONVERT::PANE::resized(
  const Stand &stand, SIZE::Sides from, SIZE::Sides to, Whole side) -> Stand {
  if (stand.fitted || from == to) return settled(stand, to, side);
  const Whole least = ::fitted(to, side);
  Whole step = std::size(VIEWPORT::STEPS) - 1;
  while (step > least && !::smaller(to, step, from, stand.step)) --step;
  const Point middle = {
    stand.middle.x * Float(to.w) / Float(from.w),
    stand.middle.y * Float(to.h) / Float(from.h)};
  return settled({step, middle, step == least}, to, side);
}

auto PIXELS::CONVERT::PANE::pulled(
  const Stand &stand, SIZE::Sides made, Whole side, Point by) -> Stand {
  if (by == Point{}) return settled(stand, made, side);
  const Float unit = VIEWPORT::scale(stand.step);
  const Point middle = {
    stand.middle.x - by.x / unit, stand.middle.y - by.y / unit};
  return settled({stand.step, middle, false}, made, side);
}

auto PIXELS::CONVERT::PANE::turned(
  const Stand &stand, SIZE::Sides made, Whole side, Point at, Integer turns)
  -> Stand {
  const Whole step = VIEWPORT::stepped(stand.step, turns);
  if (step <= ::fitted(made, side)) return settled({}, made, side);
  const Point pan = VIEWPORT::pan(stand, {Float(side), Float(side)});
  const Float unit = VIEWPORT::scale(stand.step);
  const Point held = {pan.x + at.x / unit, pan.y + at.y / unit};
  return settled(VIEWPORT::about(stand, held, step), made, side);
}
