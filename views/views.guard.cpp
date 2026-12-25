// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../text.hpp"
#include "views.foot.hpp"
#include "views.frame.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SESSION::GUARD::State;

constexpr STRING::Hot NAME = "guard", NOTE = "note.unprotected";
constexpr STRING::Hot FULL = "disk.full", UNWRITABLE = "disk.unwritable",
                      BROKEN = "disk.broken";

auto why(DISK::Answer answer) -> STRING::Hot {
  if (answer == DISK::FULL) return ::FULL;
  if (answer == DISK::UNWRITABLE || answer == DISK::ABSENT) return ::UNWRITABLE;
  return ::BROKEN;
}

auto refused() -> DISK::Answer {
  for (const Whole document : SESSION::DOCUMENTS::GET::all()) {
    const State state = SESSION::GUARD::GET::state(document);
    if (state.answer != DISK::DONE) return state.answer;
  }
  return DISK::DONE;
}

void turned() {
  static DISK::Answer told = DISK::DONE;
  const DISK::Answer answer = ::refused();
  if (answer == told) return;
  told = answer;
  if (answer == DISK::DONE) return FOOT::lower(FOOT::ALARM);
  FOOT::note(FOOT::ALARM, ::NOTE, {TEXT::get(::why(answer))});
}

const Flag filed = VIEWS::offer(Turn{.name = ::NAME, .turn = ::turned});

}  // namespace
