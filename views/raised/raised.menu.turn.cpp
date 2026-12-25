// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "raised.menu.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using MENU::state;

void taken(Whole row) {
  const STRING::Hot whose = state().name;
  const Flag acts = state().filed;
  const MENU::Line line = state().lines[row];
  if (!line.able) return;
  MENU::lower();
  if (!acts) state().answers[whose] = row;
  if (acts && line.act != nullptr) line.act();
}

}  // namespace

void PIXELS::VIEWS::MENU::settle() {
  RAISED::Hung &hung = state().hung;
  const GUI::Extent whole = size(state().lines);
  const Float deep = std::min(whole.h, RAISED::room().h);
  RAISED::hang(hung, whole.w, deep);
  lay(state().lines, hung.box);
}

auto PIXELS::VIEWS::MENU::turn(const RAISED::Press &press) -> Flag {
  if (*state().name == '\0') return false;
  if (const Whole row = pressed(); row < state().lines.size()) {
    ::taken(row);
    return true;
  }
  const Flag inside = press.stands && RAISED::holds(box(), press.at);
  if (RAISED::outside(state().hung, press)) lower();
  if (*state().name == '\0') return inside;
  if (state().filed) state().lines = lines(state().name);
  settle();
  return inside;
}

auto PIXELS::VIEWS::MENU::box() -> ROOM::Box { return state().hung.box; }
