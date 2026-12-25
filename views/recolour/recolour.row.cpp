// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <string_view>

#include "../../text.hpp"
#include "recolour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using RECOLOUR::Act;
using RECOLOUR::Held;

constexpr STRING::Hot WINDOW = "colour.window";
constexpr STRING::Hot TICKED = "recolour.on", COUNT = "recolour.count";
constexpr STRING::Hot ROW[] = {::TICKED, "recolour.on.name", ::COUNT};
constexpr STRING::Hot KEPT = "recolour.kept", NOBODY = "recolour.none";
constexpr Float LOW = 264.0f, DEEP = 292.0f;

struct Unit {
  Whole least = 0, by = 1;
  STRING::Hot sign = "";
};
constexpr Unit UNITS[] = {
  {1'000'000, 1'000'000, "M"}, {10'000, 1'000, "k"}, {}};

auto written(Whole count) -> String {
  const Unit *unit = ::UNITS;
  while (count < unit->least) ++unit;
  return std::format("{}{}", count / unit->by, unit->sign);
}

auto said(const Act &act) -> String {
  if (act.stage != RECOLOUR::FOUND) return {};
  const auto [open, kept] = act.found->count;
  if (kept != 0)
    return PIXELS::TEXT::fill(::KEPT, {::written(open), ::written(kept)});
  return open == 0 ? PIXELS::TEXT::get(::NOBODY) : ::written(open);
}

}  // namespace

void PIXELS::VIEWS::RECOLOUR::row() {
  if (std::string_view(RAISED::GET::standing()) != COLOUR::NAME) return;
  const GUI::Handle page = RAISED::GET::page();
  const Held act = raised();
  GUI::Extent room = GUI::GET::extent(page, ::WINDOW);
  room.h = act ? ::DEEP : ::LOW;
  GUI::set(page, ::WINDOW, room);
  for (const STRING::Hot id : ::ROW)
    GUI::set(page, id, GUI::Visibility{act != nullptr});
  if (!act) return;
  const Flag vain = RECOLOUR::vain(*act);
  if (!vain) act->on = CELLS::ticked(page, ::TICKED, act->on);
  CELLS::dim(page, ::TICKED, vain);
  CELLS::tick(page, ::TICKED, act->on && !vain);
  GUI::set(page, ::COUNT, GUI::Text{::said(*act)});
}
