// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.steps.hpp"
#include "raised.menu.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

auto stands() -> Flag { return *MENU::GET::standing() != '\0'; }

auto heard(const KEYS::Chord &struck, Flag repeated) -> HEARING::Answer {
  static const KEYS::Row OUT = {.chord = {.code = INPUT::KEYS::ESCAPE}};
  if (!::stands()) return HEARING::PASSED;
  if (!repeated && KEYS::met(OUT, struck)) STEPS::escape();
  return HEARING::TAKEN;
}

auto escaped() -> Flag {
  if (!::stands()) return false;
  MENU::lower();
  return true;
}

auto placed() -> GFX::Viewport { return ROOM::placed(MENU::box()); }

const Flag filed =
  HEARING::offer(
    HEARING::Gate{
      .name = MENU::PAGE, .rank = HEARING::MENU, .hear = ::heard}) &&
  STEPS::offer(
    STEPS::Step{
      .name = MENU::PAGE, .rank = STEPS::WINDOW, .escape = ::escaped}) &&
  FACE::offer(
    FACE::Page{
      .name = MENU::PAGE,
      .layout = MENU::PAGE,
      .rank = FACE::MENU,
      .place = ::placed,
      .panel = "menu.plate"});

}  // namespace
