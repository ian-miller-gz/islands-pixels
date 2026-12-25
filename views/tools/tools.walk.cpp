// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot BASE = "pixels", ABLE = "door", IDLE = "idle";

struct Way {
  STRING::Hot button = "";
  void (*act)() = nullptr;
  auto (*able)() -> Flag = nullptr;
};
constexpr Way WAYS[] = {
  {"door.undo", STEPS::undo, STEPS::GET::undoable},
  {"door.redo", STEPS::redo, STEPS::GET::redoable}};
constexpr Whole COUNT = std::size(WAYS);

Flag worn[COUNT] = {};
PANEL::Born born;

void turned() {
  const GUI::Handle page = FACE::GET::page(::BASE);
  const Flag fresh = PANEL::anew(page, ::born);
  for (Whole way = 0; way < ::COUNT; ++way) {
    const auto &[button, act, able] = ::WAYS[way];
    if (GUI::GET::clicked(page, button) && FACE::GET::over() == page) act();
    const Flag now = able();
    if (!fresh && ::worn[way] == now) continue;
    ::worn[way] = now;
    GUI::set(page, button, GUI::Style{now ? ::ABLE : ::IDLE});
  }
}

const Flag filed =
  VIEWS::offer(Turn{.name = "walk", .stage = TURN, .turn = ::turned});

}  // namespace
