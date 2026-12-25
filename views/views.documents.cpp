// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../work.hpp"
#include "views.foot.hpp"
#include "views.frame.hpp"
#include "views.steps.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "documents";
constexpr STRING::Hot HIDDEN = "note.hidden", LOCKED = "note.locked";
constexpr Whole LAST = 1000;

auto front() -> Whole { return DOCUMENTS::GET::front(); }

auto history() -> const HISTORY::History & {
  return DOCUMENTS::GET::document(::front()).history;
}

void started() {
  static Flag begun = false;
  if (!begun && DOCUMENTS::GET::all().empty())
    DOCUMENTS::open(PICTURE::create(SESSION::BLANK::GET::size()), {});
  begun = true;
}

void refused(Whole, const PICTURE::Bar &bar) {
  FOOT::note(FOOT::TOLD, bar.hidden ? ::HIDDEN : ::LOCKED);
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = HEAD, .rank = ::LAST, .turn = ::started}) &&
  DOCUMENTS::offer({.name = ::NAME, .refused = ::refused}) &&
  STEPS::offer(
    STEPS::Walk{
      .undo = [] { return DOCUMENTS::undo(::front()); },
      .redo = [] { return DOCUMENTS::redo(::front()); },
      .undoable = [] { return HISTORY::undoable(::history()); },
      .redoable = [] { return HISTORY::redoable(::history()); }}) &&
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME,
      .rank = STEPS::ACT,
      .escape = [] { return WORK::ACTS::halt(::front()); },
      .stands = [] { return WORK::ACTS::GET::busy(::front()); }});

}  // namespace
