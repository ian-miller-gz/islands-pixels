// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../composite.hpp"
#include "../../text.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot PLACE = "canvas.place", ZOOM = "canvas.zoom";
constexpr STRING::Hot SHRUNK = "canvas.shrunk", SIZE = "canvas.size";
constexpr Whole READ = 970;

void placed() {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (!hover.over) return;
  const PICTURE::Picture &picture = SURFACE::GET::shown(hover.document);
  const VIEWPORT::Cell cell = VIEWPORT::cell(hover.at);
  if (!VIEWPORT::inside(cell, picture.size)) return;
  FOOT::say(
    FOOT::PLACE, PIXELS::TEXT::fill(
                   ::PLACE, {std::to_string(cell.x), std::to_string(cell.y)}));
  FOOT::say(FOOT::COLOUR, FOOT::written(COMPOSITE::colour(picture, cell)));
}

void previewed(Whole region) {
  const Whole document = REGIONS::GET::document(region);
  if (!PREVIEW::GET::shown(region) || document == 0) return;
  const auto [w, h] = SURFACE::GET::shown(document).size;
  const String scale = std::to_string(PREVIEW::GET::scale(region));
  FOOT::say(
    FOOT::SIZE,
    PIXELS::TEXT::fill(::SIZE, {std::to_string(w), std::to_string(h)}));
  FOOT::say(FOOT::ZOOM, PIXELS::TEXT::fill(::ZOOM, {scale}));
}

void zoomed() {
  const Whole region = SPLIT::GET::focus();
  if (!PRESS::GET::shown(region)) return ::previewed(region);
  const auto [up, down] =
    VIEWPORT::STEPS[VIEWPORTS::GET::standing(region).step];
  FOOT::say(
    FOOT::ZOOM, down > 1 ? PIXELS::TEXT::fill(::SHRUNK, {std::to_string(down)})
                         : PIXELS::TEXT::fill(::ZOOM, {std::to_string(up)}));
}

void said() {
  ::placed();
  ::zoomed();
}

const Flag filed = VIEWS::offer(
  Turn{.name = "canvas.foot", .stage = TURN, .rank = ::READ, .turn = ::said});

}  // namespace
