// SPDX-License-Identifier: AGPL-3.0-or-later
#include "grid.hpp"

#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot NAME = "grid", SHOWN = "grid.shown", TICK = "✓";
constexpr RAISED::Control DOOR = {"pixels", "door.picture"};
constexpr Float HALF = 0.5f;

void switched(GUI::Handle page, Whole region) {
  GRID::Shown shown = GRID::GET::shown(region);
  if (GUI::GET::dialled(page, ::SHOWN)) {
    shown.cells = GUI::GET::value(page, ::SHOWN) > ::HALF;
    GRID::show(region, shown);
  }
  GUI::set(page, ::SHOWN, GUI::Value{shown.cells ? 1.0f : 0.0f});
  GUI::set(page, ::SHOWN, GUI::Text{shown.cells ? ::TICK : ""});
}

void turned() {
  const Whole region = SPLIT::GET::focus();
  const Whole document = REGIONS::GET::document(region);
  if (document == 0) return RAISED::lower();
  const GUI::Handle page = RAISED::GET::page();
  GRID::turn(page, document);
  ::switched(page, region);
}

auto stray(const KEYS::Chord &struck) -> Flag {
  return struck.action == INPUT::KEYS::TEXT && !struck.control &&
         struck.code >= '0' && struck.code <= '9' &&
         !GUI::GET::editing(RAISED::GET::page()).empty();
}

auto heard(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  static const KEYS::Row OUT = {.chord = {.code = INPUT::KEYS::ESCAPE}};
  const Flag ended = KEYS::met(OUT, struck) && GRID::drop();
  return ended || ::stray(struck) ? HEARING::TAKEN : HEARING::PASSED;
}

auto left(RAISED::Leaving) -> Flag {
  GRID::land();
  return true;
}

const Flag filed = RAISED::offer(
  {.name = ::NAME,
   .panel = "grid.window",
   .title = "grid.cells",
   .first = "grid.width",
   .hear = ::heard,
   .lets = true,
   .turn = ::turned,
   .leaving = ::left});

}  // namespace

void PIXELS::VIEWS::GRID::raise() {
  const Whole region = SPLIT::GET::focus();
  Shown shown = GET::shown(region);
  shown.cells = true;
  show(region, shown);
  RAISED::raise(::NAME, ::DOOR);
}
