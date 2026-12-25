// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"
#include "preview.hpp"

namespace {

constexpr STRING::Hot LINES = "preview.window";

}  // namespace

void PIXELS::VIEWS::PREVIEW::window(Whole region) {
  const GUI::Handle page = SPLIT::GET::page(region);
  const VIEWPORT::Window part = GET::window(region);
  if (part.to.x > part.from.x || part.to.y > part.from.y)
    OUTLINE::rings(page, ::LINES, part, Float(GET::scale(region)));
  else
    OUTLINE::hide(page, ::LINES, OUTLINE::RINGED);
}
