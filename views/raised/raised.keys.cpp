// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.steps.hpp"
#include "raised.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Answer;

constexpr STRING::Hot NAME = "window";

void begun() { GUI::edit(RAISED::GET::page(), RAISED::window()->first, false); }

struct Own {
  KEYS::Row row;
  void (*act)() = nullptr;
};
const Own OWN[] = {
  {{.chord = {.code = INPUT::KEYS::TAB}}, ::begun},
  {{.chord = {.code = INPUT::KEYS::ESCAPE}}, STEPS::escape},
  {{.chord = {.action = INPUT::KEYS::ENTER}}, STEPS::enter}};

auto heard(const KEYS::Chord &struck, Flag repeated) -> Answer {
  const RAISED::Window *stands = RAISED::window();
  if (stands == nullptr) return HEARING::PASSED;
  if (stands->hear != nullptr && stands->hear(struck, repeated))
    return HEARING::TAKEN;
  for (const Own &own : ::OWN) {
    if (!KEYS::met(own.row, struck)) continue;
    if (!repeated) own.act();
    return HEARING::TAKEN;
  }
  return stands->lets ? HEARING::PASSED : HEARING::TAKEN;
}

auto escaped() -> Flag {
  if (RAISED::window() == nullptr) return false;
  static_cast<void>(RAISED::leave(RAISED::ESCAPE));
  return true;
}

auto entered() -> Flag {
  const RAISED::Window *stands = RAISED::window();
  if (stands == nullptr) return false;
  if (*stands->call == '\0') return !stands->lets;
  RAISED::press(RAISED::GET::page(), stands->call);
  return true;
}

const Flag filed =
  HEARING::offer(
    HEARING::Gate{.name = ::NAME, .rank = HEARING::WINDOW, .hear = ::heard}) &&
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME,
      .rank = STEPS::WINDOW,
      .escape = ::escaped,
      .enter = ::entered});

}  // namespace

void PIXELS::VIEWS::RAISED::press(GUI::Handle page, STRING::Hot button) {
  GUI::edit(page, button, false);
  GUI::key(page, {.action = INPUT::KEYS::ENTER});
  GUI::edit(page, "");
}

void PIXELS::VIEWS::RAISED::close() {
  for (const FACE::Page &page : FACE::GET::pages())
    GUI::edit(FACE::GET::page(page.name), "");
}
