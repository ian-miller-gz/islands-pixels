// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <string_view>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

auto named(std::string_view name) -> std::string_view {
  return name.empty() ? "none" : name;
}

void stated(SHELL::Session &session) {
  session.print(
    std::format(
      "raised window {} at {} menu {} question {} chooser {}",
      ::named(RAISED::GET::standing()), ::named(RAISED::GET::at().id),
      ::named(MENU::GET::standing()), ::named(QUESTION::GET::standing()),
      ::named(CHOOSER::GET::standing())));
}

const Flag filed =
  COMMANDS::offer({"raised", "", "Prints what stands over the face", ::stated});

}  // namespace
