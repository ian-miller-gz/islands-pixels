// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot PAGE = "tools";
constexpr SEARCH::Rows ROWS = {
  .tolerance = "fill.tolerance",
  .corners = "fill.corners",
  .every = {"fill.region", "fill.every"},
  .shown = {"fill.aimed", "fill.shown"}};
constexpr Whole ASKED = 10;

void turned() {
  if (std::string_view(ROSTER::GET::hand().name) != FILL::NAME) return;
  FILL::choose(
    SEARCH::turn(FACE::GET::page(::PAGE), ::ROWS, FILL::GET::choice()));
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = "fill.options", .stage = TURN, .rank = ::ASKED, .turn = ::turned});

}  // namespace
