// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/input.hpp>

#include "../../session.hpp"
#include "marquee.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using MARQUEE::act;
using MARQUEE::SELECT::held;
using PRESS::Pull;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Char SPACE = ' ';

auto wants(const Pull &) -> Flag {
  return *MARQUEE::hand() != '\0' && act().document == 0;
}

auto size() -> PICTURE::Size {
  return DOCUMENTS::GET::picture(act().document).size;
}

void carried(MARQUEE::Act &now, PICTURE::Cell last) {
  if (!INPUT::GET::held(Whole(::SPACE))) return;
  now.from = held(
    {now.from.x + now.to.x - last.x, now.from.y + now.to.y - last.y}, ::size());
}

void turned(const Pull &pull) {
  if (pull.opened) MARQUEE::begin(pull);
  MARQUEE::Act &now = act();
  if (now.document == 0) return;
  const PICTURE::Cell to = held(VIEWPORT::cell(pull.to), ::size());
  const PICTURE::Cell last = std::exchange(now.to, to);
  now.stale = now.stale || last != to;
  now.dragged = now.dragged || last != to;
  if (MARQUEE::boxed(now.tool))
    ::carried(now, last);
  else
    MARQUEE::SELECT::along(now.path, to);
  now.released = pull.closed;
}

auto waits() -> Flag { return act().document != 0 && act().released; }

const Flag filed = PRESS::offer(
                     {.name = "marquee",
                      .rank = PRESS::TOOL,
                      .wants = ::wants,
                      .turn = ::turned,
                      .drop = [] { static_cast<void>(MARQUEE::drop()); }}) &&
                   STEPS::offer(
                     STEPS::Step{
                       .name = "marquee",
                       .rank = STEPS::PULL,
                       .escape = [] { return ::waits() && MARQUEE::drop(); },
                       .stands = ::waits});

}  // namespace

void PIXELS::VIEWS::MARQUEE::begin(const PRESS::Pull &pull) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(pull.document);
  act() = {
    .document = pull.document,
    .tool = hand(),
    .rule = rule(hand()),
    .join = SELECTION::join(pull),
    .landed = picture.piece != nullptr};
  act().rule.lattice = picture.cell;
  act().from = act().to = held(VIEWPORT::cell(pull.from), picture.size);
  SELECT::along(act().path, act().from);
}

void PIXELS::VIEWS::MARQUEE::still(const PRESS::Pull &pull) {
  if (!::wants(pull)) return;
  begin(pull);
  act().released = true;
}
