// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "views.face.hpp"
#include "views.frame.hpp"
#include "views.room.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot PAGE = "told";
constexpr STRING::Hot PLATE = "told.plate", LABEL = "told.label";
constexpr STRING::Hot TIP = "tip", LINE = "tip.label";
constexpr Whole LAST = 1000;

Flag stands = false;

void turned() {
  const GUI::Handle over = FACE::GET::over();
  ::stands = over != GUI::NONE && GUI::GET::visibility(over, ::TIP);
  if (!::stands) return;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  GUI::set(page, ::PLATE, GUI::GET::position(over, ::TIP));
  GUI::set(page, ::PLATE, GUI::GET::extent(over, ::TIP));
  GUI::set(page, ::LABEL, GUI::Text{String(GUI::GET::text(over, ::LINE))});
}

auto placed() -> GFX::Viewport {
  return ::stands ? ROOM::placed(ROOM::GET::window()) : GFX::Viewport{};
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::PAGE, .stage = TURN, .rank = ::LAST, .turn = ::turned}) &&
  FACE::offer(
    FACE::Page{
      .name = ::PAGE, .layout = ::PAGE, .rank = FACE::TOLD, .place = ::placed});

}  // namespace
