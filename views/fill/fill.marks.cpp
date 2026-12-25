// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using VIEWS::MARKS::Mark;

constexpr Mark FILL = {
  "fill",
  "................"
  "......##........"
  ".....#..#......."
  ".....#.##......."
  ".....###.#......"
  ".....##...#....."
  "....##.....#...."
  "...#.#......#..."
  "..#..........#.."
  "..############.."
  "..###########.#."
  "...#########..#."
  "....#######..##."
  ".....#####...##."
  "......###......."
  "................"};

const Flag filed = VIEWS::MARKS::offer(::FILL);

}  // namespace
