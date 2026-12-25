// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SHOWN = 130;
constexpr STRING::Hot WHYS[] = {
  "",          "note.unwritable", "note.unread", "note.unwritable",
  "note.room", "note.broken",     "note.broken", "note.broken"};

struct Marked {
  PIXELS::PALETTE::Palette palette;
  Whole turns = NONE, offer = NONE;
};
Marked last;

void opened() { SESSION::SHELF::read(); }

void written() {
  static Flag begun = false;
  if (!std::exchange(begun, true)) SESSION::SHELF::read();
  SHELF::answers();
  SHELF::files();
  if (SHELF::standing()) SHELF::rows();
}

const Flag filed =
  RAISED::offer(
    {.name = SHELF::NAME,
     .panel = "shelf.window",
     .title = "shelf.title",
     .first = "shelf.group.0",
     .lets = true,
     .opened = ::opened,
     .turn = SHELF::presses}) &&
  VIEWS::offer(
    Turn{
      .name = SHELF::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::written});

}  // namespace

void PIXELS::VIEWS::SHELF::raise() { RAISED::raise(NAME, {PAGE, RAISER}); }

auto PIXELS::VIEWS::SHELF::shown() -> const PIXELS::PALETTE::Palette & {
  return DOCUMENTS::GET::picture(DOCUMENTS::GET::front()).palette;
}

auto PIXELS::VIEWS::SHELF::filled() -> Flag {
  return DOCUMENTS::GET::front() != 0 && !shown().swatches.empty();
}

auto PIXELS::VIEWS::SHELF::standing() -> Flag {
  return String(RAISED::GET::standing()) == NAME;
}

auto PIXELS::VIEWS::SHELF::control(STRING::Hot id) -> RAISED::Control {
  return standing() ? RAISED::Control{NAME, id} : RAISED::Control{PAGE, RAISER};
}

void PIXELS::VIEWS::SHELF::call(Whole document, const String &name) {
  if (!DOCUMENTS::GET::stands(document)) return;
  PIXELS::PALETTE::Palette palette = DOCUMENTS::GET::picture(document).palette;
  if (std::exchange(palette.name, name) != name)
    static_cast<void>(PALETTE::take(document, palette));
}

void PIXELS::VIEWS::SHELF::told(
  const SESSION::SHELF::Told &told, STRING::Hot done) {
  using namespace SESSION::SHELF;
  if (told.answer == FAILED) return FOOT::note(FOOT::TOLD, ::WHYS[told.disk]);
  if (told.answer == ALIEN) return FOOT::note(FOOT::TOLD, "note.alien");
  if (*done != '\0') FOOT::note(FOOT::TOLD, done);
}

auto PIXELS::VIEWS::SHELF::GET::marked() -> Whole {
  if (!filled()) return NONE;
  const Whole turns = SESSION::LIBRARY::GET::turns();
  if (turns != ::last.turns || shown() != ::last.palette)
    ::last = {shown(), turns, SESSION::LIBRARY::found(shown())};
  return ::last.offer;
}

auto PIXELS::VIEWS::SHELF::GET::able() -> Flag {
  return filled() && SESSION::SHELF::GET::kept();
}
