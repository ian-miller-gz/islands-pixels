// SPDX-License-Identifier: AGPL-3.0-or-later
#include <generated/profile.hpp>
#include <generated/values.hpp>

#if SR_PROFILE == SR_DEBUG
#include <island/input.hpp>

#include "../text.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;

constexpr STRING::Hot POINTED =
  "pointer <x> <y> [down | up [second] | wheel <turns> [control | shift]]";
constexpr STRING::Hot WHEEL = "wheel";
constexpr Whole PLACED = 3, ACTED = 3, HOW = 4, CHORD = 5;

void rows(SHELL::Session &) {
  using VIEWS::MENU::offer;
  constexpr STRING::Hot FILE = "file";
  offer(
    {.menu = FILE,
     .id = "trial.back",
     .rank = 910,
     .act = VIEWS::STEPS::undo,
     .able = VIEWS::STEPS::GET::undoable,
     .key = "Undo"});
  offer(
    {.menu = FILE,
     .id = "trial.kept",
     .rank = 1010,
     .act = [] { VIEWS::FACE::dress(!VIEWS::FACE::GET::dark()); },
     .ticked = VIEWS::FACE::GET::dark});
}

auto says(const Vector<String> &said, Whole place, STRING::Hot term) -> Flag {
  return said.size() > place && said[place] == term;
}

void acted(const Vector<String> &said) {
  if (said.size() <= ::ACTED) return;
  if (!::says(said, ::ACTED, ::WHEEL))
    return INPUT::POINTER::press(
      ::says(said, ::HOW, "second") ? INPUT::POINTER::RIGHT
                                    : INPUT::POINTER::LEFT,
      ::says(said, ::ACTED, "down"));
  const Float turns =
    said.size() > ::HOW ? STRING::number<Float>(said[::HOW]) : 0.0f;
  INPUT::POINTER::scroll(
    turns, ::says(said, ::CHORD, "control"), ::says(said, ::CHORD, "shift"));
}

void pointed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() < ::PLACED) return COMMANDS::refused(session, ::POINTED);
  const auto at = VIEWS::ROOM::placed(
    {STRING::number<Float>(said[1]), STRING::number<Float>(said[2]), 0, 0});
  INPUT::POINTER::move(at.x, at.y);
  ::acted(said);
}

const Flag filed =
  COMMANDS::offer({"raise", "rows", "", ::rows}) &&
  COMMANDS::offer({"pointer", "", "Moves the pointer", ::pointed});

}  // namespace
#endif
