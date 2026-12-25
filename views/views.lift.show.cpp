// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "../session.hpp"
#include "views.frame.hpp"
#include "views.lift.internal.hpp"
#include "views.piece.hpp"
#include "views.press.hpp"
#include "views.selection.hpp"
#include "views.steps.hpp"
#include "views.surface.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LIFT::held;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SHOWN = 130;

void shown() {
  LIFT::Held &now = held();
  LIFT::place();
  static_cast<void>(
    SURFACE::show(now.document, LIFT::NAME, now.shown, LIFT::LIVE));
  PIECE::hold(now.document, now.lifted ? *now.shown.piece : now.lying);
  SELECTION::cover(now.document);
}

void turned() {
  LIFT::Held &now = held();
  if (now.document == 0 || now.landed) return;
  ::shown();
  if (now.landing && (now.lifted || now.lift.outline)) LIFT::finish();
}

void ended() {
  const LIFT::Held &now = held();
  if (!now.landed) return;
  SURFACE::back(now.document, LIFT::NAME);
  held() = {};
}

void told(const DOCUMENTS::Told &told) {
  if (told.document == held().document && !held().landed)
    static_cast<void>(LIFT::drop());
}

void closed(Whole document) {
  if (document == held().document) static_cast<void>(LIFT::drop());
}

auto escaped() -> Flag {
  return PRESS::GET::rank() == NONE && !held().landed && LIFT::drop();
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = LIFT::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::turned}) &&
  VIEWS::offer(Turn{.name = LIFT::NAME, .stage = AFTER, .turn = ::ended}) &&
  DOCUMENTS::offer({.name = LIFT::NAME, .told = ::told, .closed = ::closed}) &&
  STEPS::offer(
    STEPS::Step{
      .name = LIFT::NAME,
      .rank = STEPS::PULL,
      .escape = ::escaped,
      .stands = LIFT::GET::standing});

}  // namespace

auto PIXELS::VIEWS::LIFT::settle() -> Flag {
  land();
  ::turned();
  ::ended();
  return !GET::standing();
}
