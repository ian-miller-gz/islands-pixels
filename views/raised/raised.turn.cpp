// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include <island/gui/dialog.hpp>

#include "../views.frame.hpp"
#include "raised.internal.hpp"
#include "raised.menu.internal.hpp"
#include "raised.question.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using RAISED::Press;

auto landed(const FACE::Page &row, GUI::Handle page) -> GUI::Position {
  if (row.rank + 1 < FACE::RAISED) return GUI::GET::spot(page);
  const Vector<GUI::Event> &events = GUI::GET::events(page);
  const auto at =
    std::ranges::find(events, GUI::Event::PRESSED, &GUI::Event::kind);
  if (at == events.end()) return GUI::GET::spot(page);
  const String id = String(at->id);
  const ROOM::Box box = RAISED::box({row.name, id.c_str()});
  return {box.x + box.w / 2, box.y + box.h / 2};
}

auto pressed() -> Press {
  for (const FACE::Page &row : FACE::GET::pages() | std::views::reverse) {
    const GUI::Handle page = FACE::GET::page(row.name);
    if (page != GUI::NONE && GUI::GET::pressed(page))
      return {true, ::landed(row, page)};
  }
  return {};
}

void turned() {
  Press press = ::pressed();
  if (GUI::DIALOG::GET::active()) press.stands = false;
  if (QUESTION::turn(press) || MENU::turn(press)) press.stands = false;
  RAISED::drive(press);
}

void shut(GUI::Handle page) {
  const STRING::Cold open = GUI::GET::editing(page);
  const Flag taken =
    std::ranges::any_of(GUI::GET::events(page), [&](const GUI::Event &event) {
      return event.kind == GUI::Event::COMMITTED && event.id == open;
    });
  if (taken) GUI::edit(page, "");
}

const Flag filed =
  VIEWS::offer(Turn{.name = RAISED::PLATE, .stage = TURN, .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::RAISED::drive(const Press &press) {
  const Window *stands = window();
  if (stands == nullptr) return;
  const Flag counts =
    press.stands && stands->within != nullptr && stands->within(press.at);
  if (!counts && outside(state().hung, press) && leave(OUTSIDE)) return;
  pull();
  if (stands->turn != nullptr) stands->turn();
  ::shut(GET::page());
  settle();
}
