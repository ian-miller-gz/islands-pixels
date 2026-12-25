// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot NAME = "gradient";

void worked(SHELL::Session &session) {
  const auto &[ends, stands, frames, seconds] = GRADIENT::GET::told();
  session.print(
    std::format(
      "gradient work {} laid {} frames {} seconds {:.4f} owed {}",
      stands ? "stands" : "rests", DRAFT::GET::told().laid, frames, seconds,
      DRAFT::GET::owed()));
}

void guided(SHELL::Session &session) {
  constexpr STRING::Hot REGIONS[] = {"upper", "lower"};
  Flag any = false;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    const auto &[shown, ends] = GRADIENT::GET::guide(region);
    if (!shown) continue;
    any = true;
    session.print(
      std::format(
        "guide {} from {},{} to {},{}", REGIONS[region], ends.from.x,
        ends.from.y, ends.to.x, ends.to.y));
  }
  if (!any) session.print("guide none");
}

const Flag filed =
  COMMANDS::offer(
    {::NAME, "guide", "Prints the line of the pull under way", ::guided}) &&
  COMMANDS::offer({::NAME, "work", "Prints how long a pull took", ::worked});

}  // namespace
