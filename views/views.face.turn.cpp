// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <metrics.hpp>

#include "views.face.sheets.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot BAND = "islands.splash", SHADE = "shade",
                      SPAN = "pixels.dress";

Flag wanted = false, worn = false, afresh = false;
Flag rested = true;
Whole count = 0;

void left() {
  for (const FACE::Stay &stay : FACE::stays())
    if (stay.left != nullptr) stay.left();
}

void stood() {
  FACE::stand();
  ++::count;
  for (const FACE::Stay &stay : FACE::stays())
    if (stay.stood != nullptr) stay.stood();
}

}  // namespace

void PIXELS::VIEWS::FACE::dress(Flag dark) { ::wanted = dark; }

void PIXELS::VIEWS::FACE::again() { ::afresh = true; }

void PIXELS::VIEWS::FACE::wear() {
  ::worn = ::wanted;
  GUI::theme(::worn ? GUI::DARK : GUI::LIGHT);
}

void PIXELS::VIEWS::FACE::turn() {
  if (GET::dark() != ::worn) {
    const METRICS::Scope span(::SPAN);
    ::worn = ::wanted = GET::dark();
    return ::stood();
  }
  if (!::afresh && ::wanted == ::worn) return;
  if (!::rested || GET::standing()) return;
  const METRICS::Scope span(::SPAN);
  ::left();
  if (::afresh) renew();
  wear();
  ::afresh = false;
  ::stood();
}

void PIXELS::VIEWS::FACE::leave() {
  ::rested = !GET::standing();
  const GUI::Handle band = GUI::GET::document(::BAND);
  if (band == GUI::NONE) return;
  const Flag pressed =
    std::ranges::any_of(GUI::GET::events(band), [](const GUI::Event &event) {
      return event.kind == GUI::Event::CLICKED && event.id == ::SHADE;
    });
  if (pressed) ::left();
}

auto PIXELS::VIEWS::FACE::GET::dark() -> Flag {
  return GUI::GET::theme() == GUI::DARK;
}

auto PIXELS::VIEWS::FACE::GET::wanted() -> Flag { return ::wanted; }

auto PIXELS::VIEWS::FACE::GET::turns() -> Whole { return ::count; }
