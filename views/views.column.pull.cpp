// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.column.hpp"

namespace {
using PIXELS::VIEWS::COLUMN::BAR;

auto begun(GUI::Handle page) -> Flag {
  return std::ranges::any_of(
    GUI::GET::events(page), [](const GUI::Event &event) {
      return event.kind == GUI::Event::PRESSED && event.id == BAR;
    });
}

}  // namespace

auto PIXELS::VIEWS::COLUMN::pulled(GUI::Handle page) -> Flag {
  static Flag stands = false;
  const Flag now = stands || ::begun(page);
  stands = now && GUI::GET::held(page);
  return now;
}
