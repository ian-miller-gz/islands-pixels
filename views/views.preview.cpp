// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.preview.internal.hpp"

#include <array>

#include "split/split.hpp"
#include "views.press.hpp"
#include "views.regions.hpp"
#include "views.surface.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using VIEWPORT::Point;
namespace PLACES = VIEWPORT::PREVIEW;

constexpr Float HALF = 0.5f;

auto followed(Whole region, Whole canvas) -> Point {
  if (canvas != NONE) return VIEWPORTS::GET::standing(canvas).middle;
  const auto [w, h] = PREVIEW::size(region);
  return {Float(w) * ::HALF, Float(h) * ::HALF};
}

}  // namespace

void PIXELS::VIEWS::PREVIEW::choose(Whole region, Whole size) {
  if (region < SPLIT::REGIONS) kept(region).chosen = size;
}

void PIXELS::VIEWS::PREVIEW::turn(Whole region, Integer turns) {
  choose(
    region, PLACES::stepped(GET::chosen(region), GET::scale(region), turns));
}

void PIXELS::VIEWS::PREVIEW::stand(Whole region, Point middle) {
  const Point held = PLACES::middle(
    PREVIEW::size(region), VIEWPORTS::GET::screen(region), GET::scale(region),
    middle);
  if (held != GET::middle(region)) kept(region).middle = held;
}

void PIXELS::VIEWS::PREVIEW::follow(Whole region) {
  Kept &one = kept(region);
  const Whole document = REGIONS::GET::document(region);
  const Whole canvas = GET::canvas(region);
  if (canvas == NONE && document == one.document) return;
  const Point now = ::followed(region, canvas);
  if (document == one.document && now == one.canvas) return;
  one = {one.chosen, document, now, now};
}

auto PIXELS::VIEWS::PREVIEW::kept(Whole region) -> Kept & {
  static std::array<Kept, SPLIT::REGIONS> all;
  return all[region];
}

auto PIXELS::VIEWS::PREVIEW::size(Whole region) -> VIEWPORT::Size {
  return SURFACE::GET::shown(REGIONS::GET::document(region)).size;
}
