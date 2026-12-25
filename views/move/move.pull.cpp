// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "move.hpp"
#include "move.pull.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using MOVE::pull;
using PRESS::Pull;
namespace DOCUMENTS = SESSION::DOCUMENTS;

auto chorded(const Pull &press) -> Flag {
  return SELECTION::GET::picks() && (press.shift || press.alt);
}

auto inside(const Pull &press) -> Flag {
  if (pull().press.document != 0 || ::chorded(press)) return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(press.document);
  const PICTURE::Cell at = VIEWPORT::cell(press.from);
  if (picture.piece) return PICTURE::PIECE::holds(*picture.piece, at);
  return picture.selection && SELECTION::GET::picks() &&
         SELECTION::join(press) == TOOLS::SELECT::NEW &&
         PICTURE::chosen(*picture.selection, at);
}

auto handed(const Pull &) -> Flag {
  return pull().press.document == 0 && MOVE::handed();
}

void turned(const Pull &press) {
  if (press.opened)
    pull() = {
      .from = VIEWPORT::cell(press.from),
      .straight = press.shift && MOVE::handed()};
  pull().press = press;
}

auto waits() -> Flag {
  return pull().press.document != 0 && pull().press.closed;
}

void dropped() { static_cast<void>(MOVE::drop()); }

const Flag filed = PRESS::offer(
                     {.name = "move.inside",
                      .rank = PRESS::PIECE,
                      .wants = ::inside,
                      .turn = ::turned,
                      .drop = ::dropped}) &&
                   PRESS::offer(
                     {.name = MOVE::NAME,
                      .rank = PRESS::TOOL,
                      .wants = ::handed,
                      .turn = ::turned,
                      .drop = ::dropped}) &&
                   STEPS::offer(
                     STEPS::Step{
                       .name = MOVE::NAME,
                       .rank = STEPS::PULL,
                       .escape = [] { return ::waits() && MOVE::drop(); },
                       .stands = ::waits});

}  // namespace
