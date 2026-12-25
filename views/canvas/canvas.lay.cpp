// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include <island/graphics/text/text.hpp>

#include "../../views.hpp"
#include "canvas.hpp"

namespace {
using namespace PIXELS::VIEWS;
using SURFACE::Rectangle;

constexpr Float SQUARE = 8.0f;

auto ruled(Whole region, Float scale) -> SURFACE::Grid {
  const auto [w, h, x, y] = GRID::GET::lattice(REGIONS::GET::document(region));
  const auto [pixels, cells] = GRID::GET::drawn(region);
  return {
    .w = Float(w) * scale,
    .h = Float(h) * scale,
    .x = Float(x) * scale,
    .y = Float(y) * scale,
    .pixels = pixels,
    .cells = cells};
}

auto cut(const Rectangle &one, const Rectangle &other) -> Rectangle {
  const Float x = std::max(one.x, other.x), y = std::max(one.y, other.y);
  return {
    x, y, std::min(one.x + one.w, other.x + other.w) - x,
    std::min(one.y + one.h, other.y + other.h) - y};
}

void roomed(Whole region, SURFACE::Look look, GFX::Pass &pass) {
  if (!SIZED::GET::stands(look.document)) return;
  const auto &[x, y, w, h] = SIZED::GET::frame();
  const Float west = std::round(Float(x) * look.scale);
  const Float north = std::round(Float(y) * look.scale);
  look.checker = {
    look.left + west, look.top + north,
    std::round(Float(x + Integer(w)) * look.scale) - west,
    std::round(Float(y + Integer(h)) * look.scale) - north};
  look.crop = ::cut(look.crop, look.checker);
  look.grid = {};
  look.bare = true;
  SURFACE::lay(region, look, pass);
}

}  // namespace

void PIXELS::VIEWS::CANVAS::lay(Whole region, GFX::Pass &pass) {
  const auto [x, y, w, h] = SPLIT::GET::body(region);
  const Whole document = REGIONS::GET::document(region);
  if (document == 0 || w <= 0.0f || h <= 0.0f) return;
  const Whole step = VIEWPORTS::GET::standing(region).step;
  const Float scale = VIEWPORT::scale(step);
  const auto [from, to] = VIEWPORTS::GET::window(region);
  const SURFACE::Look look{
    .document = document,
    .crop = {x, y, w, h},
    .left = std::round(x - from.x * scale),
    .top = std::round(y - from.y * scale),
    .scale = scale,
    .halves = VIEWPORT::halves(step),
    .square = ::SQUARE * std::max(1.0f, std::round(GFX::TEXT::GET::scale())),
    .grid = ::ruled(region, scale)};
  ::roomed(region, look, pass);
  SURFACE::lay(region, look, pass);
}
