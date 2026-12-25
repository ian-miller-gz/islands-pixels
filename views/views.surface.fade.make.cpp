// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <memory>
#include <utility>

#include "views.frame.hpp"
#include "views.surface.fade.share.hpp"
#include "views.surface.worker.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot NAME = "surface.fade";

std::array<WORK::Desk, SURFACE::FADE::SHARES> desks{
  WORK::Desk{true}, WORK::Desk{true}, WORK::Desk{true}, WORK::Desk{true}};

const Flag filed = VIEWS::offer(Turn{.name = ::NAME, .stage = HEAD, .turn = [] {
                                       for (WORK::Desk &desk : ::desks)
                                         WORK::turn(desk);
                                     }});

}  // namespace

void PIXELS::VIEWS::SURFACE::FADE::make(Sheet &sheet) {
  if (sheet.begun || std::ranges::any_of(::desks, WORK::GET::busy)) return;
  sheet.begun = true;
  sheet.rows.assign(sheet.knots.size(), Vector<Made>(sheet.tiles.size()));
  for (Whole share = 0; share < SHARES; ++share) {
    const auto held = std::make_shared<Share>(shared(sheet, share));
    WORK::ask(
      ::desks[share], {.turn = [held] { return turned(*held); },
                       .land = [held] { landed(*held); },
                       .drop = [] {}});
  }
}

void PIXELS::VIEWS::SURFACE::FADE::leave(Sheet &sheet) {
  if (sheet.begun && sheet.landed < SHARES)
    for (WORK::Desk &desk : ::desks) static_cast<void>(WORK::halt(desk));
  sheet = {.texture = sheet.texture, .whole = sheet.whole};
}

void PIXELS::VIEWS::SURFACE::FADE::close() {
  for (WORK::Desk &desk : ::desks) WORK::close(desk);
  sheets().clear();
}
