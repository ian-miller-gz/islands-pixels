// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <string_view>

#include <island/graphics/windows.hpp>

#include "../views.hpp"
#include "../work.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot NOTHING = "none";

auto named(std::string_view text) -> std::string_view {
  return text.empty() ? ::NOTHING : text;
}

void stated(SHELL::Session &session) {
  const ROOM::Box window = ROOM::GET::window();
  session.print(
    std::format(
      "state dress {} tool {} note {} pages {} busy {} window {}x{}",
      FACE::GET::dark() ? "dark" : "light", ::named(ROSTER::GET::hand().name),
      ::named(FOOT::GET::note()), FACE::GET::pages().size(),
      WORK::ACTS::GET::busy() ? "yes" : "no", window.w, window.h));
}

void scaled(SHELL::Session &session) {
  const Float screen = GFX::WINDOWS::MAIN::viewport().w;
  session.print(std::format("scale {}", screen / ROOM::GET::window().w));
}

void undone(SHELL::Session &) { STEPS::undo(); }

void redone(SHELL::Session &) { STEPS::redo(); }

const Flag filed =
  COMMANDS::offer({"state", "", "Prints how the program stands", ::stated}) &&
  COMMANDS::offer({"scale", "", "Prints screen pixels a unit", ::scaled}) &&
  COMMANDS::offer({"undo", "", "Undoes the last edit", ::undone}) &&
  COMMANDS::offer({"redo", "", "Redoes the last edit", ::redone});

}  // namespace
