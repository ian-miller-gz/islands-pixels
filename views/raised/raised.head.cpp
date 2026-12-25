// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "raised.internal.hpp"

namespace {
using namespace PIXELS::VIEWS;
using RAISED::PLATE;

constexpr STRING::Hot GROUND = "raised.plate", GRIP = "raised.head",
                      TITLE = "raised.title";

auto placed() -> GFX::Viewport {
  return RAISED::window() == nullptr ? GFX::Viewport{}
                                     : ROOM::placed(RAISED::state().hung.box);
}

const Flag filed = FACE::offer(
  FACE::Page{
    .name = PLATE,
    .layout = PLATE,
    .rank = FACE::RAISED - 1,
    .place = ::placed,
    .panel = ::GROUND});

}  // namespace

void PIXELS::VIEWS::RAISED::settle() {
  const Window *stands = window();
  if (stands == nullptr) return;
  Standing &now = state();
  const GUI::Extent size = GUI::GET::extent(GET::page(), stands->panel);
  const Float wide = std::round(size.w), deep = std::round(size.h);
  Hung &hung = now.hung;
  if (now.pulled)
    hung.box = within({hung.box.x, hung.box.y, wide, deep}, room());
  else
    hang(hung, wide, deep);
  const GUI::Handle plate = FACE::GET::page(PLATE);
  GUI::set(plate, ::GRIP, GUI::Position{hung.box.x, hung.box.y});
  GUI::set(plate, ::GRIP, GUI::Extent{hung.box.w, HEAD});
  GUI::set(plate, ::TITLE, GUI::Text{now.title});
}

void PIXELS::VIEWS::RAISED::pull() {
  if (window() == nullptr) return;
  Standing &now = state();
  const auto at = GUI::GET::position(FACE::GET::page(PLATE), ::GRIP);
  if (at.x == now.hung.box.x && at.y == now.hung.box.y) return;
  now.pulled = true;
  now.hung.box.x = std::round(at.x);
  now.hung.box.y = std::round(at.y);
}

auto PIXELS::VIEWS::RAISED::room() -> ROOM::Box {
  const ROOM::Box whole = ROOM::GET::window();
  const Float top = ROOM::GET::top();
  return {0.0f, top, whole.w, std::max(whole.h - top, 0.0f)};
}
