// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.face.hpp"
#include "views.frame.hpp"
#include "views.room.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot BASE = "pixels", FOOT = "foot";
constexpr STRING::Hot DOORS = "doors";

void lowered(GUI::Handle page, STRING::Hot id, Float down) {
  GUI::Position at = GUI::GET::position(page, id);
  if (at.y == down) return;
  at.y = down;
  GUI::set(page, id, at);
}

void turned() {
  const GUI::Handle page = FACE::GET::page(::BASE);
  ::lowered(page, ::DOORS, ROOM::GET::top());
  ::lowered(page, ::FOOT, ROOM::GET::window().h - ROOM::AIR - ROOM::FOOT);
}

const Flag filed =
  FACE::offer(FACE::Page{.name = ::BASE, .layout = ::BASE}) &&
  VIEWS::offer(Turn{.name = "base", .stage = TURN, .turn = ::turned});

}  // namespace
