// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.press.hpp"
#include "views.regions.hpp"
#include "views.viewports.internal.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;
using VIEWPORT::Stand;

constexpr Float HALF = 0.5f;

auto loose(Whole region, VIEWPORT::Size old) -> Stand {
  return {
    VIEWPORT::fit(old, VIEWPORTS::GET::screen(region)),
    {Float(old.w) * ::HALF, Float(old.h) * ::HALF},
    false};
}

}  // namespace

void PIXELS::VIEWS::VIEWPORTS::shift(
  Whole document, VIEWPORT::Point by, VIEWPORT::Size old) {
  auto &kept = stands()[document];
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    Stand &stand = kept[region];
    const Flag shows =
      PRESS::GET::shown(region) && REGIONS::GET::document(region) == document;
    if (stand.fitted && shows) stand = ::loose(region, old);
    if (!stand.fitted)
      stand.middle = {stand.middle.x + by.x, stand.middle.y + by.y};
  }
}
