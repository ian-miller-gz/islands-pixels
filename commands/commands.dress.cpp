// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../cartridge.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot NAME = "dress", TOLD = "dress <light | dark>";

void stated(SHELL::Session &session) {
  const auto [own, kept, launcher, worn] = VIEWS::DRESS::GET::state();
  const Flag shut = SETTINGS::GET::standing() == NONE;
  session.print(
    std::format(
      "dress from {} worn {} kept {} launcher {} turns {} waiting {} window {}",
      own ? "own" : "launcher", FACE::GET::dark() ? "dark" : "light",
      PIXELS::DRESS::named(kept), PIXELS::DRESS::named(launcher),
      FACE::GET::turns(), VIEWS::DRESS::GET::waiting() ? "yes" : "no",
      shut ? "shut" : SETTINGS::GET::page().name));
}

const Flag filed =
  COMMANDS::offer({::NAME, "", "Prints the theme and whose it is", ::stated}) &&
  COMMANDS::offer(
    {::NAME, "light", ::TOLD,
     [](SHELL::Session &) { VIEWS::DRESS::choose(PIXELS::DRESS::LIGHT); }}) &&
  COMMANDS::offer({::NAME, "dark", ::TOLD, [](SHELL::Session &) {
                     VIEWS::DRESS::choose(PIXELS::DRESS::DARK);
                   }});

}  // namespace
