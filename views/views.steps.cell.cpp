// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.face.sheets.hpp"
#include "views.frame.hpp"
#include "views.steps.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

GUI::Handle opened = GUI::NONE;

void noted() { ::opened = FACE::GET::open(); }

auto closed() -> Flag {
  const GUI::Handle page = ::opened == GUI::NONE ? FACE::GET::open() : ::opened;
  if (page == GUI::NONE || GUI::GET::editing(page).empty()) return false;
  return GUI::edit(page, "") == 0;
}

const Flag filed =
  VIEWS::offer(Turn{.name = "cell", .stage = AFTER, .turn = ::noted}) &&
  STEPS::offer(
    STEPS::Step{.name = "cell", .rank = STEPS::CELL, .escape = ::closed});

}  // namespace
