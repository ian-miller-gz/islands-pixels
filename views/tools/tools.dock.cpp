// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "tools.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot BUTTON = "tools.dock", HINT = "tools.handle.hint";
constexpr STRING::Hot DOCKED = "selected", FLOATING = "entry";

Flag worn = false;
PANEL::Born born;

void pressed(GUI::Handle page) {
  if (!GUI::GET::clicked(page, ::BUTTON) || FACE::GET::over() != page) return;
  PANEL::Place place = PANEL::GET::place();
  place.docked = !place.docked;
  PANEL::stand(place);
}

void dressed(GUI::Handle page, Flag docked) {
  GUI::set(page, ::BUTTON, GUI::Style{docked ? ::DOCKED : ::FLOATING});
  GUI::set(page, PANEL::HANDLE, GUI::Carry{.pointer = !docked});
  GUI::set(
    page, ::HINT, GUI::Text{docked ? String() : PIXELS::TEXT::get(::HINT)});
}

}  // namespace

void PIXELS::VIEWS::PANEL::dock(GUI::Handle page) {
  ::pressed(page);
  const Flag docked = GET::place().docked;
  SPLIT::give(PIXELS::TOOLS::PANEL::given(docked));
  const Flag fresh = anew(page, ::born);
  if (!fresh && ::worn == docked) return;
  ::worn = docked;
  ::dressed(page, docked);
  RAISED::rest(PAGE, docked ? "" : PLATE);
}
