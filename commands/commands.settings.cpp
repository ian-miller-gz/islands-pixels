// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../cartridge.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace VALUES = SESSION::VALUES;

constexpr STRING::Hot NAME = "settings";
constexpr STRING::Hot KEYS[] = {
  "wheel", "outline", "letters", "theme", "shade"};

void stated(SHELL::Session &session) {
  const Flag shut = SETTINGS::GET::standing() == NONE;
  String line = std::format(
    "{} page {}", ::NAME, shut ? "shut" : SETTINGS::GET::page().name);
  for (const STRING::Hot key : ::KEYS) {
    const VALUES::Row *row = VALUES::GET::row(key);
    line += std::format(
      " {} {}", key, row == nullptr ? String("absent") : row->get(NONE));
  }
  session.print(
    line + std::format(
             " written {} first {}", VALUES::affirmed(VALUES::GET::written()),
             VALUES::affirmed(VALUES::GET::settled())));
}

void written(SHELL::Session &session) {
  session.print(String("written ") + VALUES::affirmed(VALUES::GET::written()));
}

void phased(SHELL::Session &session) {
  session.print(std::format("phase {:.0f}", ANTS::GET::phase()));
}

const Flag filed =
  COMMANDS::offer({::NAME, "", "Prints the settings", ::stated}) &&
  COMMANDS::offer(
    {::NAME, "written", "Prints whether the disk has them", ::written}) &&
  COMMANDS::offer(
    {::NAME, "phase", "Prints how far the outline has moved", ::phased});

}  // namespace
