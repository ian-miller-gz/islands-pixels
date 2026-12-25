// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PIXELS::DRESS::DARK;
using PIXELS::DRESS::LIGHT;
using PIXELS::DRESS::State;

constexpr STRING::Hot CHOSEN = "selected", REST = "place";

struct Choice {
  STRING::Hot id = "";
  void (*act)() = nullptr;
  auto (*holds)(const State &state) -> Flag = nullptr;
};
constexpr Choice CHOICES[] = {
  {"settings.follow", VIEWS::DRESS::follow,
   [](const State &state) { return !state.own; }},
  {"settings.own",
   [] { VIEWS::DRESS::choose(VIEWS::DRESS::GET::state().worn); },
   [](const State &state) { return state.own; }},
  {"settings.light", [] { VIEWS::DRESS::choose(LIGHT); },
   [](const State &state) { return state.worn == LIGHT; }},
  {"settings.dark", [] { VIEWS::DRESS::choose(DARK); },
   [](const State &state) { return state.worn == DARK; }}};

void turned(GUI::Handle page) {
  for (const Choice &one : ::CHOICES)
    if (GUI::GET::clicked(page, one.id)) one.act();
  const State state = VIEWS::DRESS::GET::state();
  for (const Choice &one : ::CHOICES)
    GUI::set(page, one.id, GUI::Style{one.holds(state) ? ::CHOSEN : ::REST});
}

const Flag filed = SETTINGS::offer(
  {.name = "theme",
   .rank = SETTINGS::THEME,
   .first = "settings.follow",
   .turn = ::turned});

}  // namespace
