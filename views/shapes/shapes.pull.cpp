// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include <island/input.hpp>

#include "../../session.hpp"
#include "shapes.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PRESS::Pull;
using SHAPES::act;

constexpr Char SPACE = ' ';

auto wants(const Pull &pull) -> Flag {
  return *SHAPES::GET::hand() != '\0' && !pull.alt && act().document == 0;
}

auto placed(VIEWPORT::Point at) -> PICTURE::Cell {
  const auto &now = act();
  if (std::string_view(now.tool) != SHAPES::LINE) return VIEWPORT::cell(at);
  const Whole size = now.choice.pen.size;
  const auto [x, y] = TOOLS::BRUSH::seat(at, size);
  const Integer half = (Integer(size) - 1) / 2;
  return {x + half, y + half};
}

void begun(const Pull &pull) {
  act() = {
    .document = pull.document,
    .tool = SHAPES::GET::hand(),
    .choice = SHAPES::GET::choice(),
    .first = SESSION::COLOURS::GET::first()};
  TOOLS::SHAPE::Rule &rule = act().choice.rule;
  rule.even = rule.even || pull.shift;
  rule.centred = rule.centred || pull.control;
  act().from = act().to = ::placed(pull.from);
}

void turned(const Pull &pull) {
  if (pull.opened) ::begun(pull);
  SHAPES::Act &now = act();
  if (now.document == 0) return;
  const PICTURE::Cell last = std::exchange(now.to, ::placed(pull.to));
  if (INPUT::GET::held(Whole(::SPACE))) {
    now.from.x += now.to.x - last.x;
    now.from.y += now.to.y - last.y;
  }
  now.released = pull.closed;
}

auto waits() -> Flag { return act().document != 0 && act().released; }

const Flag filed = PRESS::offer(
                     {.name = "shapes",
                      .rank = PRESS::TOOL,
                      .wants = ::wants,
                      .turn = ::turned,
                      .drop = [] { static_cast<void>(SHAPES::drop()); }}) &&
                   STEPS::offer(
                     STEPS::Step{
                       .name = "shapes",
                       .rank = STEPS::PULL,
                       .escape = [] { return ::waits() && SHAPES::drop(); },
                       .stands = ::waits});

}  // namespace

auto PIXELS::VIEWS::SHAPES::act() -> Act & {
  static Act one;
  return one;
}

auto PIXELS::VIEWS::SHAPES::drop() -> Flag {
  const Act last = std::exchange(act(), {});
  if (last.opened) DRAFT::drop();
  return last.document != 0;
}
