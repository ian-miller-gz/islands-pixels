// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../tools.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LAYERS::Press;
namespace DOCUMENTS = SESSION::DOCUMENTS;

struct Route {
  Press press;
  String id;
  const LAYERS::Taker *taker = nullptr;
  Flag stands = false, deaf = false;
};
Route route;
Flag spent = false;

void begun(GUI::Handle page, const String &id) {
  const Press press = LAYERS::pressed(page, id);
  if (press.layer != 0) ::route = {.press = press, .id = id, .stands = true};
}

void turned(GUI::Handle page, Flag closed, Flag click) {
  if (!::route.stands) return;
  Press &press = ::route.press;
  const auto [x, y] = press.from;
  press.at = GUI::GET::spot(page);
  press.closed = closed;
  if (TOOLS::CARRY::begun({x, y}, {press.at.x, press.at.y}))
    press.travelled = true;
  if (::route.taker == nullptr && !::route.deaf)
    ::route.taker = LAYERS::taken(press);
  if (::route.taker != nullptr && !::route.deaf)
    ::route.taker->turn(press);
  else if (click && !::route.deaf)
    LAYERS::clicked(press);
  press.opened = false;
  if (!closed) return;
  ::spent = ::route.taker != nullptr;
  ::route = {};
}

auto gone() -> Flag {
  const Press &press = ::route.press;
  return press.document != DOCUMENTS::GET::front() ||
         PICTURE::place(DOCUMENTS::GET::picture(press.document), press.layer) ==
           NONE;
}

}  // namespace

void PIXELS::VIEWS::LAYERS::presses() {
  const GUI::Handle page = GET::page();
  ::spent = false;
  if (::gone()) static_cast<void>(drop());
  for (const GUI::Event &event : GUI::GET::events(page)) {
    const String id(event.id);
    if (event.kind == GUI::Event::PRESSED) {
      ::turned(page, true, false);
      ::begun(page, id);
    }
    if (event.kind == GUI::Event::CLICKED && id == ::route.id)
      ::turned(page, true, true);
  }
  ::turned(page, !GUI::GET::held(page), false);
}

auto PIXELS::VIEWS::LAYERS::spent() -> Flag { return ::spent; }

auto PIXELS::VIEWS::LAYERS::drop() -> Flag {
  const Taker *taker = ::route.taker;
  if (!::route.stands || ::route.deaf) return false;
  ::route.deaf = true;
  if (taker != nullptr && taker->drop != nullptr) taker->drop();
  return taker != nullptr;
}

auto PIXELS::VIEWS::LAYERS::GET::taker() -> STRING::Hot {
  const Flag stands = ::route.taker != nullptr && !::route.deaf;
  return stands ? ::route.taker->name : "";
}
