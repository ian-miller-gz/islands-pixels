// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "colour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using COLOUR::Part;

constexpr Whole SHOWN = 120;
constexpr STRING::Hot HEADS[] = {
  "colour.first", "colour.second", "colour.swatch"};

auto parts() -> const Vector<Part> & {
  static const Vector<Part> PARTS = {
    COLOUR::square(), COLOUR::strips(), COLOUR::cells(), COLOUR::hex(),
    COLOUR::name()};
  return PARTS;
}

void opened() {
  static_cast<void>(COLOUR::begin());
  RAISED::title(::HEADS[COLOUR::GET::subject().kind]);
}

auto stands() -> Flag {
  const COLOUR::Subject subject = COLOUR::GET::subject();
  return subject.kind != COLOUR::SWATCH ||
         (subject.document == SESSION::DOCUMENTS::GET::front() &&
          COLOUR::GET::whole());
}

void turned() {
  const GUI::Handle page = RAISED::GET::page();
  COLOUR::read(page);
  COLOUR::note(page);
  if (!::stands()) RAISED::lower();
}

void written() {
  if (!COLOUR::GET::standing()) return;
  COLOUR::tell();
  for (const Part &part : ::parts()) part.write(RAISED::GET::page());
}

const Flag filed =
  RAISED::offer(
    {.name = COLOUR::NAME,
     .panel = "colour.window",
     .title = "colour.first",
     .first = "colour.hex",
     .seat = RAISED::COLUMN,
     .within = COLOUR::within,
     .hear = COLOUR::heard,
     .lets = true,
     .opened = ::opened,
     .turn = ::turned,
     .leaving = COLOUR::leaving}) &&
  VIEWS::offer(
    Turn{
      .name = COLOUR::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::written});

}  // namespace

void PIXELS::VIEWS::COLOUR::read(GUI::Handle page) {
  hold(page);
  for (const Part &part : ::parts()) part.read(page);
}
