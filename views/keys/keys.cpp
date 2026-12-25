// SPDX-License-Identifier: AGPL-3.0-or-later
#include "keys.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PIXELS::KEYS::Chord;
using PIXELS::KEYS::Row;

const Row SUMMONS = {
  .area = "Program", .act = "Shortcuts", .chord = {.code = Whole('?')}};

auto summoned() -> Flag {
  SETTINGS::raise(SETTINGS::SHORTCUTS);
  return true;
}

auto heard(const Chord &struck, Flag repeated) -> HEARING::Answer {
  if (VIEWS::KEYS::silenced() || !PIXELS::KEYS::met(::SUMMONS, struck))
    return HEARING::PASSED;
  if (repeated) return HEARING::TAKEN;
  if (SETTINGS::GET::standing() == SETTINGS::SHORTCUTS)
    SETTINGS::lower();
  else
    static_cast<void>(::summoned());
  return HEARING::TAKEN;
}

void turned(GUI::Handle page) {
  VIEWS::KEYS::tick(page);
  VIEWS::KEYS::list(page);
}

const Flag filed = SETTINGS::offer(
                     {.name = "shortcuts",
                      .rank = SETTINGS::SHORTCUTS,
                      .first = "keys.plain",
                      .stood = VIEWS::KEYS::stand,
                      .turn = ::turned,
                      .hear = ::heard}) &&
                   HEARING::offer(HEARING::Act{::SUMMONS, ::summoned, true});

}  // namespace
