// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "move.pull.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using MOVE::pull;
using MOVE::Pulled;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace MOVING = TOOLS::MOVE;

constexpr Whole CARRIED = 105;

void ended() {
  if (std::exchange(pull(), {}).press.standing)
    static_cast<void>(PRESS::drop());
}

void stilled(const Pulled &now) {
  const PRESS::Pull press = now.press;
  if (!press.closed) return;
  pull() = {};
  static_cast<void>(SELECTION::still(press));
}

auto opened(Pulled &now) -> Flag {
  if (now.opened) return LIFT::GET::standing() || (::ended(), false);
  const LIFT::Answer answer =
    LIFT::open(now.press.document, MOVE::lift(now.press.control));
  if (answer == LIFT::REFUSED) ::ended();
  return answer == LIFT::OPEN && (now.opened = true);
}

void carried() {
  Pulled &now = pull();
  if (now.press.document == 0) return;
  if (!now.press.dragged) return ::stilled(now);
  if (!::opened(now)) return;
  const PICTURE::Cell to = VIEWPORT::cell(now.press.to);
  const auto [x, y] =
    MOVING::held(to.x - now.from.x, to.y - now.from.y, now.straight);
  LIFT::show(
    MOVING::moved(
      LIFT::GET::first(), x, y,
      DOCUMENTS::GET::picture(now.press.document).size));
  if (!now.press.closed) return;
  LIFT::land();
  now = {};
}

void told(const DOCUMENTS::Told &told) {
  Pulled &now = pull();
  if (
    told.edit.kind != PICTURE::FRAMED || told.document != now.press.document ||
    !now.press.standing)
    return;
  const Integer sign = told.way == DOCUMENTS::UNDONE ? 1 : -1;
  now.from.x += sign * told.edit.corner.x;
  now.from.y += sign * told.edit.corner.y;
}

void closed(Whole document) {
  if (document == pull().press.document) static_cast<void>(MOVE::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = MOVE::NAME,
      .stage = TURN,
      .rank = ::CARRIED,
      .turn = ::carried}) &&
  DOCUMENTS::offer({.name = "move.pull", .told = ::told, .closed = ::closed});

}  // namespace

auto PIXELS::VIEWS::MOVE::pull() -> Pulled & {
  static Pulled one;
  return one;
}

auto PIXELS::VIEWS::MOVE::drop() -> Flag {
  const Pulled last = std::exchange(pull(), {});
  if (last.opened) static_cast<void>(LIFT::drop());
  return last.press.document != 0;
}
