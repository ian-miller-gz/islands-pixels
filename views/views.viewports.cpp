// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.viewports.hpp"

#include "../session.hpp"
#include "views.regions.hpp"
#include "views.room.hpp"
#include "views.surface.hpp"
#include "views.viewports.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using VIEWPORT::Point;
using VIEWPORT::Stand;

constexpr Float HALF = 0.5f;

auto size(Whole region) -> PICTURE::Size {
  return SURFACE::GET::shown(REGIONS::GET::document(region)).size;
}

const Flag filed =
  SESSION::DOCUMENTS::offer({.name = "viewports", .closed = [](Whole document) {
                               VIEWPORTS::stands().erase(document);
                             }});

}  // namespace

auto PIXELS::VIEWS::VIEWPORTS::stands() -> Stands & {
  static Stands kept;
  return kept;
}

void PIXELS::VIEWS::VIEWPORTS::stand(Whole region, const Stand &stand) {
  const Whole document = REGIONS::GET::document(region);
  if (document == 0 || region >= SPLIT::REGIONS) return;
  stands()[document][region] = {
    stand.step, VIEWPORT::walled(stand.middle, ::size(region)), stand.fitted};
}

void PIXELS::VIEWS::VIEWPORTS::zoom(Whole region, Point at, Whole step) {
  Stand now = GET::standing(region);
  const VIEWPORT::Span screen = GET::screen(region);
  now.middle = VIEWPORT::middle(GET::window(region).from, screen, now.step);
  stand(region, VIEWPORT::about(now, at, step));
}

void PIXELS::VIEWS::VIEWPORTS::zoom(Whole region, Whole step) {
  stand(region, {step, GET::standing(region).middle, false});
}

void PIXELS::VIEWS::VIEWPORTS::pan(Whole region, Point by) {
  const auto [step, middle, fitted] = GET::standing(region);
  stand(region, {step, {middle.x + by.x, middle.y + by.y}, false});
}

auto PIXELS::VIEWS::VIEWPORTS::GET::standing(Whole region) -> Stand {
  const Whole document = REGIONS::GET::document(region);
  if (document == 0 || region >= SPLIT::REGIONS) return {};
  const PICTURE::Size size = ::size(region);
  const auto at = stands().find(document);
  const Stand kept = at == stands().end() ? Stand{} : at->second[region];
  if (!kept.fitted)
    return {kept.step, VIEWPORT::walled(kept.middle, size), false};
  return {
    VIEWPORT::fit(size, screen(region)),
    {Float(size.w) * ::HALF, Float(size.h) * ::HALF}};
}

auto PIXELS::VIEWS::VIEWPORTS::GET::screen(Whole region) -> VIEWPORT::Span {
  const auto body = SPLIT::GET::body(region);
  return {body.w, body.h};
}

auto PIXELS::VIEWS::VIEWPORTS::GET::window(Whole region) -> VIEWPORT::Window {
  const auto [x, y, w, h] = SPLIT::GET::body(region);
  if (REGIONS::GET::document(region) == 0 || w <= 0.0f || h <= 0.0f) return {};
  const Stand now = standing(region);
  const Float scale = VIEWPORT::scale(now.step);
  const Point from =
    VIEWPORT::settled(VIEWPORT::pan(now, {w, h}), {x, y}, now.step);
  return {from, {from.x + w / scale, from.y + h / scale}};
}

auto PIXELS::VIEWS::VIEWPORTS::GET::at(Whole region, Float x, Float y)
  -> Point {
  const auto spot = ROOM::placed({x, y, 0.0f, 0.0f});
  const auto body = SPLIT::GET::body(region);
  const Float scale = VIEWPORT::scale(standing(region).step);
  const Point from = window(region).from;
  return {
    from.x + (spot.x - body.x) / scale, from.y + (spot.y - body.y) / scale};
}
