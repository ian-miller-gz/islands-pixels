// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot PAGE = "tools", OPTIONS = "wand.options";
constexpr SEARCH::Rows ROWS = {
  .tolerance = "wand.tolerance",
  .corners = "wand.corners",
  .every = {"wand.region", "wand.every"},
  .shown = {"wand.aimed", "wand.shown"}};
constexpr Float DEEP = 112.0f;
constexpr Whole ASKED = 10;

void turned() {
  if (std::string_view(ROSTER::GET::hand().name) != WAND::NAME) return;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  WAND::choose(SEARCH::turn(page, ::ROWS, WAND::GET::choice()));
  SELECTION::hang(page, {::OPTIONS, ::DEEP});
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::OPTIONS, .stage = TURN, .rank = ::ASKED, .turn = ::turned});

}  // namespace
