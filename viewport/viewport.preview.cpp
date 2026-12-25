// SPDX-License-Identifier: AGPL-3.0-or-later
#include "viewport.preview.hpp"

#include <algorithm>
#include <cmath>
#include <iterator>

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWPORT;

constexpr Float HALF = 0.5f;
constexpr Whole MOST = STEPS[std::size(STEPS) - 1].up;
constexpr Integer LAST = std::size(PREVIEW::SIZES) - 1;

auto middle(Float side, Float room, Float canvas) -> Float {
  if (side <= room) return side * ::HALF;
  return std::clamp(canvas, room * ::HALF, side - room * ::HALF);
}

auto corner(Float middle, Float body, Float screen, Whole scale) -> Float {
  return std::round(body + screen * ::HALF - middle * Float(scale));
}

}  // namespace

auto PIXELS::VIEWPORT::PREVIEW::best(Size picture, Span screen) -> Whole {
  if (picture.w == 0 || picture.h == 0) return 1;
  const Float room =
    std::min(screen.w / Float(picture.w), screen.h / Float(picture.h));
  return Whole(std::clamp(std::floor(room), 1.0f, Float(::MOST)));
}

auto PIXELS::VIEWPORT::PREVIEW::scale(Whole chosen, Size picture, Span screen)
  -> Whole {
  return chosen == BEST ? best(picture, screen) : chosen;
}

auto PIXELS::VIEWPORT::PREVIEW::stepped(
  Whole chosen, Whole scale, Integer turns) -> Whole {
  const auto below = std::ranges::lower_bound(SIZES, scale);
  const auto above = std::ranges::upper_bound(SIZES, scale);
  const Integer from =
    turns > 0 ? above - std::begin(SIZES) - 1 : below - std::begin(SIZES);
  const Whole found = SIZES[std::clamp(from + turns, Integer{0}, ::LAST)];
  return (turns > 0 ? found > scale : found < scale) ? found : chosen;
}

auto PIXELS::VIEWPORT::PREVIEW::middle(
  Size picture, Span screen, Whole scale, Point canvas) -> Point {
  const Float by = Float(scale);
  return {
    ::middle(Float(picture.w), screen.w / by, canvas.x),
    ::middle(Float(picture.h), screen.h / by, canvas.y)};
}

auto PIXELS::VIEWPORT::PREVIEW::corner(
  Point middle, Point body, Span screen, Whole scale) -> Point {
  return {
    ::corner(middle.x, body.x, screen.w, scale),
    ::corner(middle.y, body.y, screen.h, scale)};
}

auto PIXELS::VIEWPORT::PREVIEW::seen(const Window &canvas, Size picture)
  -> Flag {
  const auto [from, to] = whole(canvas, picture);
  return from.x > 0 || from.y > 0 || to.x < Integer(picture.w) ||
         to.y < Integer(picture.h);
}

auto PIXELS::VIEWPORT::PREVIEW::cut(const Window &canvas, Size picture)
  -> Window {
  return {walled(canvas.from, picture), walled(canvas.to, picture)};
}
