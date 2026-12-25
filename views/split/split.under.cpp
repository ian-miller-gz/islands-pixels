// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <iterator>
#include <utility>

#include "../views.hearing.hpp"
#include "split.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot HEARD[] = {
  SPLIT::PAGES[SPLIT::UPPER], SPLIT::PAGES[SPLIT::LOWER], SPLIT::BASE};

struct Followed {
  std::array<GUI::Position, std::size(HEARD)> spots;
  Whole last = 0, polls = 0;
};
Followed followed;

void follow() {
  if (::followed.polls == GUI::GET::polls()) return;
  ::followed.polls = GUI::GET::polls();
  Whole moved = ::followed.last, struck = NONE;
  for (Whole at = 0; at < std::size(::HEARD); ++at) {
    const GUI::Handle page = FACE::GET::page(::HEARD[at]);
    const GUI::Position spot = GUI::GET::spot(page);
    if (spot != std::exchange(::followed.spots[at], spot)) moved = at;
    if (GUI::GET::pressed(page)) struck = at;
  }
  ::followed.last = struck == NONE ? moved : struck;
}

auto covered() -> Flag {
  const GUI::Handle over = FACE::GET::over(), claims = GUI::GET::claimed();
  return std::ranges::any_of(FACE::GET::pages(), [&](const FACE::Page &page) {
    const GUI::Handle handle = FACE::GET::page(page.name);
    return page.rank > FACE::REGION && handle != GUI::NONE &&
           (handle == over || handle == claims);
  });
}

auto holds(const ROOM::Box &box, GUI::Position at) -> Flag {
  return at.x >= box.x && at.x < box.x + box.w && at.y >= box.y &&
         at.y < box.y + box.h;
}

void pressed() {
  SPLIT::loosen();
  SPLIT::focus(SPLIT::GET::under());
}

const Flag filed = [] {
  HEARING::pressed(::pressed);
  return true;
}();

}  // namespace

auto PIXELS::VIEWS::SPLIT::GET::under() -> Whole {
  ::follow();
  if (::covered()) return NONE;
  const GUI::Position at = ::followed.spots[::followed.last];
  for (const Whole region : {UPPER, LOWER})
    if (shown(region) && ::holds(box(region), at)) return region;
  return NONE;
}
