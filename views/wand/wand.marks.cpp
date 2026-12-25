// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using VIEWS::MARKS::Mark;

constexpr Mark WAND = {
  "wand",
  "................"
  "..........x....."
  "..........x....."
  "................"
  ".......xx.#.xx.."
  ".........###...."
  "........####...."
  ".......####....."
  "......####x....."
  ".....####.x....."
  "....####........"
  "...####........."
  "..####.........."
  ".####..........."
  ".###............"
  "................"};

const Flag filed = VIEWS::MARKS::offer(::WAND);

}  // namespace
