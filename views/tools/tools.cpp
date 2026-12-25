// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.hpp"

#include <metrics.hpp>

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot NAME = "panel";
constexpr STRING::Hot HEARD = "pixels.panel.heard";
constexpr STRING::Hot SETTLED = "pixels.panel.settled";
constexpr Whole LAST = 800;

void heard() {
  const METRICS::Scope span(::HEARD);
  const GUI::Handle page = FACE::GET::page(PANEL::PAGE);
  PANEL::dock(page);
  PANEL::hold(page);
}

void settled() {
  const METRICS::Scope span(::SETTLED);
  const GUI::Handle page = FACE::GET::page(PANEL::PAGE);
  PANEL::settle(page);
  PANEL::loosen(page);
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::heard}) &&
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::LAST, .turn = ::settled}) &&
  FACE::offer(
    FACE::Page{
      .name = PANEL::PAGE,
      .layout = PANEL::PAGE,
      .rank = FACE::TOOLS,
      .panel = PANEL::PLATE});

}  // namespace

auto PIXELS::VIEWS::PANEL::anew(GUI::Handle page, Born &born) -> Flag {
  const Born now = {page, GUI::GET::generation(page)};
  if (now.page == born.page && now.generation == born.generation) return false;
  born = now;
  return true;
}
