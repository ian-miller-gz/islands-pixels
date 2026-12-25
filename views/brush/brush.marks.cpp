// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"
#include "brush.hpp"

namespace {
using namespace PIXELS;
using VIEWS::MARKS::Mark;

constexpr Mark ROUND = {
  "round",
  "................"
  "................"
  ".....x####x....."
  "...x########x..."
  "...##########..."
  "..x##########x.."
  "..############.."
  "..############.."
  "..############.."
  "..############.."
  "..x##########x.."
  "...##########..."
  "...x########x..."
  ".....x####x....."
  "................"
  "................"};

constexpr Mark SQUARE = {
  "square",
  "................"
  "................"
  "..############.."
  "..############.."
  "..############.."
  "..############.."
  "..############.."
  "..############.."
  "..############.."
  "..############.."
  "..############.."
  "..############.."
  "..############.."
  "..############.."
  "................"
  "................"};

const Flag filed =
  VIEWS::MARKS::offer(::ROUND) && VIEWS::MARKS::offer(::SQUARE);

}  // namespace

auto PIXELS::VIEWS::BRUSH::mark(Flag round) -> STRING::Hot {
  return round ? "mark.round" : "mark.square";
}
