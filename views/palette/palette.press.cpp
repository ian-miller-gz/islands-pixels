// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.press.hpp"

#include <island/gui/nga.hpp>

#include "../../disk.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using VIEWS::PALETTE::Route;
using VIEWS::PALETTE::route;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Float QUICK = 0.4f;

struct Clicked {
  Whole document = 0, swatch = NONE;
  Float when = 0.0f;
};
Clicked last;

void begun(GUI::Handle page, const String &id) {
  const Whole swatch = VIEWS::PALETTE::part(page, id);
  if (swatch == NONE) return;
  route() = {
    .document = DOCUMENTS::GET::front(),
    .swatch = swatch,
    .id = id,
    .from = GUI::GET::spot(page),
    .copy = GUI::GET::chorded(page).control};
}

void clicked() {
  const Whole document = route().document, swatch = route().swatch;
  if (route().travelled || route().deaf) return;
  const Float now = DISK::GET::clock();
  const auto [there, before, when] = ::last;
  const Flag twice =
    there == document && before == swatch && now - when <= ::QUICK;
  ::last = {document, twice ? NONE : swatch, now};
  VIEWS::PALETTE::choose(document, swatch);
  if (twice)
    VIEWS::PALETTE::press({document, swatch, VIEWS::PALETTE::SWATCH, true});
}

void turned(GUI::Handle page, Flag closed) {
  Route &now = route();
  if (now.document == 0) return;
  const auto [x, y] = GUI::GET::spot(page);
  if (TOOLS::CARRY::begun({now.from.x, now.from.y}, {x, y}))
    now.travelled = true;
  if (now.travelled && !now.deaf) VIEWS::PALETTE::carry(page, closed);
  if (closed) route() = {};
}

void asked(GUI::Handle page) {
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(page);
  if (!ask.asked) return;
  const Whole swatch = VIEWS::PALETTE::part(page, String(ask.target));
  VIEWS::PALETTE::choose(
    DOCUMENTS::GET::front(), swatch, VIEWS::PALETTE::SECOND);
}

}  // namespace

void PIXELS::VIEWS::PALETTE::presses() {
  const GUI::Handle page = GET::page();
  if (route().document != DOCUMENTS::GET::front()) static_cast<void>(drop());
  for (const GUI::Event &event : GUI::GET::events(page)) {
    const String id(event.id);
    if (event.kind == GUI::Event::PRESSED) {
      ::turned(page, true);
      ::begun(page, id);
    }
    if (event.kind == GUI::Event::CLICKED && id == route().id) {
      ::turned(page, false);
      ::clicked();
    }
  }
  ::turned(page, !GUI::GET::held(page));
  ::asked(page);
}

auto PIXELS::VIEWS::PALETTE::route() -> Route & {
  static Route route;
  return route;
}
