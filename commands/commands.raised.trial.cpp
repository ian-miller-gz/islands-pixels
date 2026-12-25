// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.raised.trial.hpp"

#include <generated/profile.hpp>
#include <generated/values.hpp>

#if SR_PROFILE == SR_DEBUG
#include <format>

#include "../text.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using COMMANDS::TRIAL::heard;
using COMMANDS::TRIAL::NAME;

constexpr RAISED::Control DOOR = {"pixels", "door.picture"},
                          APPLY = {"trial", "trial.apply"};
constexpr STRING::Hot ROWS = "trial.rows";
constexpr STRING::Hot LEAVINGS[] = {
  "escape", "button", "outside", "replaced", "called"};

auto left(RAISED::Leaving how) -> Flag {
  heard().left = ::LEAVINGS[how];
  return true;
}

void numbered(GUI::Handle page) {
  const Whole first = GUI::GET::first(page, ::ROWS);
  for (Whole row = 0; row < GUI::GET::window(page, ::ROWS); ++row)
    GUI::set(
      page, std::format("{}.{}", ::ROWS, row).c_str(),
      GUI::Text{std::format("{}", first + row + 1)});
}

void turned() {
  const GUI::Handle page = RAISED::GET::page();
  ::numbered(page);
  if (GUI::GET::clicked(page, "trial.apply")) ++heard().applied;
  if (GUI::GET::clicked(page, "trial.cancel")) RAISED::lower();
}

void raised(Flag lets) {
  RAISED::offer(
    {.name = NAME,
     .panel = "trial.window",
     .title = "trial.title",
     .first = "trial.name",
     .call = "trial.apply",
     .lets = lets,
     .opened = [] { ++heard().opened; },
     .turn = ::turned,
     .leaving = ::left});
  RAISED::raise(NAME, ::DOOR);
}

auto at() -> const RAISED::Control & {
  return *RAISED::GET::standing() == '\0' ? ::DOOR : ::APPLY;
}

void questioned(SHELL::Session &) {
  const auto &get = PIXELS::TEXT::get;
  QUESTION::raise(
    NAME,
    {.text = get("trial.question"),
     .answers = {get("trial.all"), get("trial.one"), get("trial.none")}},
    ::at());
}

void listed(SHELL::Session &) {
  MENU::raise(
    NAME,
    {{.text = PIXELS::TEXT::get("trial.kept"), .ticked = true},
     {.text = PIXELS::TEXT::get("trial.idle"), .able = false},
     {.text = PIXELS::TEXT::get("trial.back")}},
    ::at());
}

void chosen(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  CHOOSER::raise(NAME, {.folder = said.size() > 2 ? said[2] : "."}, ::at());
}

const Flag filed =
  RAISED::offer({.name = NAME, .panel = "trial.window"}) &&
  COMMANDS::offer(
    {"raise", "trial", "", [](SHELL::Session &) { ::raised(false); }}) &&
  COMMANDS::offer(
    {"raise", "lets", "", [](SHELL::Session &) { ::raised(true); }}) &&
  COMMANDS::offer({"raise", "question", "", ::questioned}) &&
  COMMANDS::offer({"raise", "items", "", ::listed}) &&
  COMMANDS::offer({"raise", "chooser", "", ::chosen}) &&
  COMMANDS::offer({"raise", "told", "", COMMANDS::TRIAL::told});

}  // namespace
#endif
