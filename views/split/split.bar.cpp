// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "split.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GUI::Event;

constexpr STRING::Hot GROUND = "region.ground";
constexpr STRING::Hot REST = "divider", KEYED = "accent";

struct Pull {
  Flag stands = false;
  Float written = 0.0f, share = SPLIT::SHARE;
};
Pull pulled;

auto pressed(GUI::Handle page) -> Flag {
  return std::ranges::any_of(GUI::GET::events(page), [](const Event &event) {
    return event.kind == Event::PRESSED && event.id == SPLIT::GRIP;
  });
}

void followed(Float at) {
  const ROOM::Box room = SPLIT::whole();
  if (at == ::pulled.written || room.h <= 0.0f) return;
  const Float deep = room.y + room.h - SPLIT::BAR - at;
  SPLIT::share(deep / room.h);
  if (SPLIT::GET::opened()) return;
  SPLIT::Standing shut = SPLIT::state();
  shut.share = ::pulled.share;
  SPLIT::stand(shut);
}

}  // namespace

void PIXELS::VIEWS::SPLIT::pull() {
  const GUI::Handle page = FACE::GET::page(BASE);
  if (::pressed(page)) {
    ::pulled.stands = true;
    ::pulled.share = state().share;
  }
  if (GUI::GET::clicked(page, GRIP)) open(!GET::opened());
  if (!::pulled.stands) return;
  ::followed(GUI::GET::position(page, GRIP).y);
  ::pulled.stands = GUI::GET::held(page);
}

void PIXELS::VIEWS::SPLIT::seat() {
  const GUI::Handle page = FACE::GET::page(BASE);
  const ROOM::Box window = ROOM::GET::window(), room = whole();
  const ROOM::Box bar = parts().bar;
  const Float foot = GET::opened() ? room.y + room.h : bar.y;
  ::pulled.written = bar.y;
  GUI::set(page, GRIP, GUI::Position{bar.x, bar.y});
  GUI::set(page, GRIP, GUI::Extent{bar.w, bar.h});
  GUI::set(page, GRIP, GUI::Style{gripped() ? ::KEYED : ::REST});
  GUI::set(page, ::GROUND, GUI::Position{room.x, room.y});
  GUI::set(
    page, ::GROUND, GUI::Extent{window.w - room.x - room.w, window.h - foot});
}
