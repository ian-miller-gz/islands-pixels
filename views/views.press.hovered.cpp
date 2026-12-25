// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include <island/gui/nga.hpp>

#include "split/split.hpp"
#include "views.press.internal.hpp"
#include "views.regions.hpp"
#include "views.room.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

auto holds(const VIEWPORT::Window &window, VIEWPORT::Point at) -> Flag {
  return at.x >= window.from.x && at.y >= window.from.y && at.x < window.to.x &&
         at.y < window.to.y;
}

}  // namespace

auto PIXELS::VIEWS::PRESS::GET::shown(Whole region) -> Flag {
  return region < SPLIT::REGIONS && REGIONS::GET::document(region) != 0 &&
         std::string_view(SPLIT::GET::view(region)) == VIEW;
}

auto PIXELS::VIEWS::PRESS::placed(Whole region, GUI::Position place)
  -> VIEWPORT::Point {
  const GUI::Handle page = SPLIT::GET::page(region);
  const auto [x, y] = GUI::NGA::GET::pan(page, BOARD);
  const auto [across, down] = GUI::NGA::GET::zoom(page, BOARD);
  const ROOM::Box body = ROOM::boxed(SPLIT::GET::body(region));
  return VIEWPORTS::GET::at(
    region, body.x + (place.x - x) * across, body.y + (place.y - y) * down);
}

auto PIXELS::VIEWS::PRESS::GET::hovered() -> Hover {
  const Whole region = held().stands ? held().pull.region : SPLIT::GET::under();
  if (!shown(region)) return {};
  const GUI::Position spot = GUI::GET::spot(SPLIT::GET::page(region));
  const VIEWPORT::Point at =
    held().fed ? held().pull.to : VIEWPORTS::GET::at(region, spot.x, spot.y);
  return {
    region, REGIONS::GET::document(region), at,
    ::holds(VIEWPORTS::GET::window(region), at)};
}
