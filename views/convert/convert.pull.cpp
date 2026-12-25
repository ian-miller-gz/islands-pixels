// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>

#include "convert.panes.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;
namespace PANE = PURE::PANE;
using GUI::NGA::Ask;
using VIEWPORT::Point;
using VIEWPORT::Stand;

constexpr STRING::Hot BOARDS[] = {"convert.before", "convert.after"};

struct Pull {
  STRING::Hot board = "";
  Sides made;
  Point from;
  Stand before;
};
Pull hand;
Float turned = 0.0f;

auto stands() -> Flag { return *::hand.board != '\0'; }

void begun(GUI::Handle page, const Stand &stand, Sides made) {
  if (::hand.made != made) release();
  for (const STRING::Hot board : ::BOARDS)
    if (const Ask press = GUI::NGA::GET::pressed(page, board); press.asked)
      ::hand = {board, made, {press.x, press.y}, stand};
}

auto pulled(GUI::Handle page, const Stand &stand, Whole side) -> Stand {
  const auto [board, made, from, before] = ::hand;
  const Float unit = Float(side) / GUI::GET::extent(page, board).w;
  const Ask stroke = GUI::NGA::GET::stroked(page, board);
  const Ask lift = GUI::NGA::GET::lifted(page, board);
  const Ask &last = lift.asked ? lift : stroke;
  if (lift.asked || !stroke.asked) release();
  if (!last.asked) return stand;
  return PANE::pulled(
    before, made, side, {(last.x - from.x) * unit, (last.y - from.y) * unit});
}

auto wheeled(GUI::Handle page, const Stand &stand, Sides made, Whole side)
  -> Stand {
  for (const STRING::Hot board : ::BOARDS) {
    const GUI::NGA::Wheel wheel = GUI::NGA::GET::wheel(page, board);
    if (wheel.turns == 0.0f) continue;
    const Float unit = Float(side) / GUI::GET::extent(page, board).w;
    const Integer turns = VIEWPORT::notched(::turned, wheel.turns);
    if (turns == 0) continue;
    return PANE::turned(
      stand, made, side, {wheel.across * unit, wheel.down * unit}, turns);
  }
  return stand;
}

}  // namespace

auto PIXELS::VIEWS::CONVERT::pull(
  GUI::Handle page, const Stand &stand, Sides made, Whole side) -> Stand {
  ::begun(page, stand, made);
  return ::stands() ? ::pulled(page, stand, side)
                    : ::wheeled(page, strayed(stand, made, side), made, side);
}

void PIXELS::VIEWS::CONVERT::release() { ::hand = {}; }
