// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>

#include "colour.internal.hpp"

namespace {

auto seated(Float along, Float side, Float wide) -> Float {
  return std::clamp(along * side - wide / 2, 0.0f, side - wide);
}

}  // namespace

auto PIXELS::VIEWS::COLOUR::spot(GUI::Handle page, STRING::Hot board) -> Spot {
  const GUI::NGA::Ask press = GUI::NGA::GET::pressed(page, board);
  const GUI::NGA::Ask stroke = GUI::NGA::GET::stroked(page, board);
  const GUI::NGA::Ask lift = GUI::NGA::GET::lifted(page, board);
  if (deaf()) return {};
  const GUI::NGA::Ask &last = lift.asked ? lift : stroke.asked ? stroke : press;
  if (!last.asked) return {};
  const GUI::Extent size = GUI::GET::extent(page, board);
  return {
    std::clamp(last.x / size.w, 0.0f, 1.0f),
    std::clamp(last.y / size.h, 0.0f, 1.0f), true};
}

void PIXELS::VIEWS::COLOUR::mark(
  GUI::Handle page, STRING::Hot board, STRING::Hot mark, const Spot &spot) {
  const auto [w, h] = GUI::GET::extent(page, board);
  const GUI::Extent size = GUI::GET::extent(page, mark);
  GUI::NGA::set(page, board, GUI::NGA::Bounds{0.0f, w, 0.0f, h});
  GUI::set(
    page, mark,
    GUI::Position{
      ::seated(spot.across, w, size.w), ::seated(spot.down, h, size.h)});
}
