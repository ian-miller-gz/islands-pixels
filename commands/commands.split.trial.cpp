// SPDX-License-Identifier: AGPL-3.0-or-later
#include <generated/profile.hpp>
#include <generated/values.hpp>

#if SR_PROFILE == SR_DEBUG
#include <algorithm>
#include <format>
#include <utility>

#include "../cartridge.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot NAME = "trial", COMMAND = "split";
constexpr STRING::Hot PAGES[] = {"pixels", "upper", "lower"};
constexpr STRING::Hot SPOKEN[] = {"upper", "lower"}, NOTHING = "none";
constexpr Whole RANK = 2;

struct Heard {
  Whole stood = 0, left = 0;
  Whole turned = 0;
  Whole focus = NONE, turns = 0;
};
Heard heard;

auto region(Whole number) -> STRING::Hot {
  return number < SPLIT::REGIONS ? ::SPOKEN[number] : ::NOTHING;
}

void shown(SHELL::Session &) {
  static const Flag filed = SPLIT::offer(
    {.name = ::NAME,
     .title = "view.trial",
     .rank = ::RANK,
     .stood = [](Whole) { ++::heard.stood; },
     .left = [](Whole) { ++::heard.left; },
     .turn = [](Whole) { ++::heard.turns; }});
  static_cast<void>(filed);
}

auto named(STRING::Hot view) -> STRING::Hot {
  return *view == '\0' ? ::NOTHING : view;
}

void told(SHELL::Session &session) {
  session.print(
    std::format(
      "trial stood {} left {} turned {} pressed {} under {} before {}",
      ::heard.stood, ::heard.left, ::heard.turned, ::region(::heard.focus),
      ::region(SPLIT::GET::under()),
      ::named(SPLIT::GET::before(SPLIT::LOWER))));
}

void pressed() {
  ::heard.turned = std::exchange(::heard.turns, 0);
  if (std::ranges::any_of(::PAGES, [](STRING::Hot page) {
        return GUI::GET::pressed(FACE::GET::page(page));
      }))
    ::heard.focus = SPLIT::GET::focus();
}

const Flag filed =
  VIEWS::offer(Turn{.name = "parted", .stage = TURN, .turn = ::pressed}) &&
  COMMANDS::offer({::COMMAND, "trial", "", ::shown}) &&
  COMMANDS::offer(
    {::COMMAND, "show", "",
     [](SHELL::Session &) { SPLIT::show(SPLIT::LOWER, ::NAME); }}) &&
  COMMANDS::offer(
    {::COMMAND, "follow", "",
     [](SHELL::Session &) { VIEWS::REGIONS::follow(SPLIT::LOWER, true); }}) &&
  COMMANDS::offer({::COMMAND, "told", "", ::told});

}  // namespace
#endif
