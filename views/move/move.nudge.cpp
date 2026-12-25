// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../disk.hpp"
#include "../../session.hpp"
#include "move.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace MOVING = TOOLS::MOVE;
namespace NATIVE = INPUT::KEYS;

constexpr STRING::Hot RUN = "move.nudge";
constexpr Float PATIENCE = 1.0f;

struct Run {
  Whole document = 0;
  Float last = 0.0f;
};
Run run;

auto stepped(const PICTURE::Piece &piece, PICTURE::Cell by, Whole document)
  -> PICTURE::Piece {
  return MOVING::moved(
    piece, by.x, by.y, DOCUMENTS::GET::picture(document).size);
}

auto begun(Whole document) -> Flag {
  if (::run.document == document && LIFT::GET::standing()) return true;
  return LIFT::open(document, MOVE::lift(false)) == LIFT::OPEN;
}

void turned() {
  if (::run.document == 0) return;
  if (!LIFT::GET::standing()) return void(::run = {});
  const Flag over = DISK::GET::clock() - ::run.last >= ::PATIENCE;
  if (over || FACE::GET::standing()) MOVE::settle();
}

auto steers(const KEYS::Chord &struck) -> Flag {
  const Flag arrow =
    struck.action >= NATIVE::LEFT && struck.action <= NATIVE::DOWN;
  return arrow || struck == KEYS::Chord{.code = NATIVE::ESCAPE};
}

auto heard(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (!::steers(struck)) MOVE::settle();
  return HEARING::PASSED;
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::RUN, .stage = TURN, .turn = ::turned}) &&
  HEARING::offer(
    HEARING::Gate{.name = ::RUN, .rank = HEARING::CELL, .hear = ::heard}) &&
  DOCUMENTS::offer(
    {.name = ::RUN,
     .aimed = [](Whole) { MOVE::settle(); },
     .fronted = [](Whole) { MOVE::settle(); }});

}  // namespace

auto PIXELS::VIEWS::MOVE::nudge(PICTURE::Cell by) -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (!able(front)) return false;
  if (::run.document == 0) {
    if (STEPS::GET::standing()) return false;
    const Piece first = MOVING::first(DOCUMENTS::GET::picture(front));
    if (MOVING::alike(::stepped(first, by, front), first)) return true;
  }
  if (!::begun(front)) return true;
  LIFT::show(::stepped(LIFT::GET::piece(), by, front));
  ::run = {front, DISK::GET::clock()};
  return true;
}

void PIXELS::VIEWS::MOVE::settle() {
  if (std::exchange(::run, {}).document != 0) static_cast<void>(LIFT::settle());
}
