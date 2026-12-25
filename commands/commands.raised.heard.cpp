// SPDX-License-Identifier: AGPL-3.0-or-later
#include <generated/profile.hpp>
#include <generated/values.hpp>

#include "commands.raised.trial.hpp"

#if SR_PROFILE == SR_DEBUG
#include <format>

#include "../cartridge.hpp"
#include "../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using COMMANDS::TRIAL::heard;
using COMMANDS::TRIAL::NAME;

constexpr Whole LAST = 1000;

auto owner(GUI::Handle document) -> STRING::Hot {
  for (const FACE::Page &page : FACE::GET::pages())
    if (document != GUI::NONE && FACE::GET::page(page.name) == document)
      return page.name;
  return "none";
}

auto passed(const KEYS::Chord &, Flag) -> HEARING::Answer {
  ++heard().keys;
  return HEARING::PASSED;
}

void turned() {
  if (GUI::GET::pressed(FACE::GET::page("layers"))) ++heard().layers;
  if (const Whole one = QUESTION::taken(NAME); one != NONE)
    heard().answer = one + 1;
  if (const Whole one = MENU::taken(NAME); one != NONE) heard().item = one + 1;
  if (String path; CHOOSER::taken(NAME, path))
    heard().path = path.empty() ? "left" : path;
}

const Flag filed =
  HEARING::offer(
    HEARING::Gate{.name = NAME, .rank = HEARING::REGIONS, .hear = ::passed}) &&
  VIEWS::offer(
    Turn{.name = NAME, .stage = TURN, .rank = ::LAST, .turn = ::turned});

}  // namespace

auto PIXELS::COMMANDS::TRIAL::heard() -> Heard & {
  static Heard since;
  return since;
}

void PIXELS::COMMANDS::TRIAL::told(SHELL::Session &session) {
  const Heard &now = heard();
  session.print(
    std::format(
      "trial opened {} left {} applied {} answer {} item {} path {}",
      now.opened, now.left, now.applied, now.answer, now.item, now.path));
  session.print(
    std::format(
      "beneath keys {} layers {} listener {} claim {}", now.keys, now.layers,
      ::owner(GUI::GET::focused()), ::owner(GUI::GET::claimed())));
}
#endif
