// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.steps.hpp"
#include "raised.question.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

auto stands() -> Flag { return *QUESTION::GET::standing() != '\0'; }

void begun() {
  GUI::edit(FACE::GET::page(QUESTION::PAGE), QUESTION::BUTTONS[0], false);
}

struct Own {
  KEYS::Row row;
  void (*act)() = nullptr;
};
const Own OWN[] = {
  {{.chord = {.code = INPUT::KEYS::TAB}}, ::begun},
  {{.chord = {.code = INPUT::KEYS::ESCAPE}}, STEPS::escape},
  {{.chord = {.action = INPUT::KEYS::ENTER}}, STEPS::enter}};

auto heard(const KEYS::Chord &struck, Flag repeated) -> HEARING::Answer {
  if (!::stands()) return HEARING::PASSED;
  for (const Own &own : ::OWN)
    if (!repeated && KEYS::met(own.row, struck)) own.act();
  return HEARING::TAKEN;
}

auto escaped() -> Flag {
  if (!::stands()) return false;
  QUESTION::leave();
  return true;
}

auto entered() -> Flag {
  if (!::stands()) return false;
  QUESTION::enter();
  return true;
}

auto placed() -> GFX::Viewport { return ROOM::placed(QUESTION::box()); }

const Flag filed =
  HEARING::offer(
    HEARING::Gate{
      .name = QUESTION::PAGE, .rank = HEARING::QUESTION, .hear = ::heard}) &&
  STEPS::offer(
    STEPS::Step{
      .name = QUESTION::PAGE,
      .rank = STEPS::WINDOW,
      .escape = ::escaped,
      .enter = ::entered}) &&
  FACE::offer(
    FACE::Page{
      .name = QUESTION::PAGE,
      .layout = QUESTION::PAGE,
      .rank = FACE::QUESTION,
      .place = ::placed,
      .panel = "question.plate"});

}  // namespace
