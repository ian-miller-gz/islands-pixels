// SPDX-License-Identifier: AGPL-3.0-or-later
#include "settings.hpp"

#include <utility>

#include "../../cartridge.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

const KEYS::Row SUMMONS = {
  .area = "Program",
  .act = "Settings",
  .chord = {.code = ',', .control = true}};

Whole shown = NONE;

auto summoned() -> Flag {
  RAISED::raise(SETTINGS::NAME, SETTINGS::DOOR);
  return true;
}

auto heard(const KEYS::Chord &struck, Flag repeated) -> HEARING::Answer {
  for (const SETTINGS::Page &one : SETTINGS::GET::pages())
    if (one.hear != nullptr && one.hear(struck, repeated))
      return HEARING::TAKEN;
  if (!KEYS::met(::SUMMONS, struck)) return HEARING::PASSED;
  if (!repeated) static_cast<void>(::summoned());
  return HEARING::TAKEN;
}

void turned();

void opened() {
  ::shown = NONE;
  ::turned();
}

auto window(STRING::Hot first) -> RAISED::Window {
  return {
    .name = SETTINGS::NAME,
    .panel = "settings.ask",
    .title = "settings.title",
    .first = first,
    .hear = ::heard,
    .opened = ::opened,
    .turn = ::turned};
}

void turned() {
  const GUI::Handle page = RAISED::GET::page();
  SETTINGS::press(page);
  SETTINGS::show(page);
  SETTINGS::reset(page);
  const SETTINGS::Page &front = SETTINGS::GET::page();
  if (std::exchange(::shown, front.rank) != front.rank) {
    RAISED::offer(::window(front.first));
    if (front.stood != nullptr) front.stood(page);
  }
  if (front.turn != nullptr) front.turn(page);
}

const Flag filed = RAISED::offer(::window("")) &&
                   HEARING::offer(HEARING::Act{::SUMMONS, ::summoned});

}  // namespace
