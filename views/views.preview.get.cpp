// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "split/split.hpp"
#include "views.press.hpp"
#include "views.preview.internal.hpp"
#include "views.regions.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PIXELS;
using VIEWPORT::Point;
namespace PLACES = VIEWPORT::PREVIEW;
}  // namespace

auto PIXELS::VIEWS::PREVIEW::GET::shown(Whole region) -> Flag {
  return std::string_view(SPLIT::GET::view(region)) == VIEW;
}

auto PIXELS::VIEWS::PREVIEW::GET::canvas(Whole region) -> Whole {
  const Whole other = region == SPLIT::UPPER ? SPLIT::LOWER : SPLIT::UPPER;
  const Flag one =
    REGIONS::GET::document(region) == REGIONS::GET::document(other);
  return one && PRESS::GET::shown(other) ? other : NONE;
}

auto PIXELS::VIEWS::PREVIEW::GET::chosen(Whole region) -> Whole {
  return region < SPLIT::REGIONS ? kept(region).chosen : PLACES::BEST;
}

auto PIXELS::VIEWS::PREVIEW::GET::scale(Whole region) -> Whole {
  return PLACES::scale(
    chosen(region), size(region), VIEWPORTS::GET::screen(region));
}

auto PIXELS::VIEWS::PREVIEW::GET::middle(Whole region) -> Point {
  return PLACES::middle(
    size(region), VIEWPORTS::GET::screen(region), scale(region),
    kept(region).middle);
}

auto PIXELS::VIEWS::PREVIEW::GET::corner(Whole region) -> Point {
  const auto body = SPLIT::GET::body(region);
  return PLACES::corner(
    middle(region), {body.x, body.y}, {body.w, body.h}, scale(region));
}

auto PIXELS::VIEWS::PREVIEW::GET::window(Whole region) -> VIEWPORT::Window {
  const Whole one = canvas(region);
  if (one == NONE) return {};
  const VIEWPORT::Window window = VIEWPORTS::GET::window(one);
  const VIEWPORT::Size picture = size(region);
  return PLACES::seen(window, picture) ? PLACES::cut(window, picture)
                                       : VIEWPORT::Window{};
}
