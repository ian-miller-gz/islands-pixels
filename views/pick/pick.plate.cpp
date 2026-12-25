// SPDX-License-Identifier: AGPL-3.0-or-later
#include "pick.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot PAGE = "tools", PLATE = "pick.plate";
constexpr Float AWAY = 16.0f;
constexpr Whole LAST = 130;

auto seated(Float at, Float side, Float room) -> Float {
  const Float after = at + ::AWAY;
  return after + side <= room ? after : at - ::AWAY - side;
}

void turned() {
  const GUI::Handle page = FACE::GET::page(::PAGE);
  const PICK::Pulling &pulling = PICK::pulling();
  GUI::set(page, ::PLATE, GUI::Visibility{pulling.stands});
  if (!pulling.stands) return;
  const auto [x, y] = GUI::GET::spot(SPLIT::GET::page(pulling.region));
  const auto [w, h] = GUI::GET::extent(page, ::PLATE);
  const ROOM::Box room = ROOM::GET::window();
  GUI::set(
    page, ::PLATE,
    GUI::Position{::seated(x, w, room.w), ::seated(y, h, room.h)});
  GUI::set(page, "pick.plate.new", CELLS::coloured(PICK::worn(pulling)));
  GUI::set(page, "pick.plate.old", CELLS::coloured(pulling.old));
}

const Flag filed = VIEWS::offer(
  Turn{.name = PICK::NAME, .stage = TURN, .rank = ::LAST, .turn = ::turned});

}  // namespace
