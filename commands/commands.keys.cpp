// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <ranges>

#include "../text.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PIXELS::KEYS::Row;

constexpr STRING::Hot NAME = "keys", LIST = "keys.rows";

auto strays() -> Whole {
  return Whole(std::ranges::count_if(HEARING::GET::rows(), [](const Row &row) {
    return !PIXELS::TEXT::stated(PIXELS::KEYS::id(row));
  }));
}

void stated(SHELL::Session &session) {
  const Flag open = SETTINGS::GET::standing() == SETTINGS::SHORTCUTS;
  session.print(
    std::format(
      "keys clash {} stray {} letters {} list {} first {}",
      PIXELS::KEYS::clashes(HEARING::GET::rows()).size(), ::strays(),
      HEARING::GET::silent() ? "off" : "on", open ? "open" : "shut",
      open ? GUI::GET::first(RAISED::GET::page(), ::LIST) : 0));
}

void listed(SHELL::Session &session) {
  for (const auto &keys :
       HEARING::GET::listed() | std::views::chunk_by(PIXELS::KEYS::alike)) {
    const Vector<Row> rows(keys.begin(), keys.end());
    session.print(
      std::format(
        "{} {} {} {}", ::NAME, rows.front().area, rows.front().act,
        PIXELS::KEYS::spelled(rows)));
  }
}

const Flag filed =
  COMMANDS::offer({::NAME, "", "Prints how the keys stand", ::stated}) &&
  COMMANDS::offer({::NAME, "list", "Prints every key", ::listed});

}  // namespace
