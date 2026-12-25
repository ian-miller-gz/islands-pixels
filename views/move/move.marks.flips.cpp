// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using VIEWS::MARKS::Mark;

constexpr Mark ACROSS = {
  "across",
  ".......xx......."
  "................"
  ".......xx......."
  ".....#....#....."
  ".....#.xx.x....."
  "....##....xx...."
  "....##.xx.xx...."
  "...###....x.x..."
  "...###.xx.x.x..."
  "..####....x..x.."
  "..####.xx.x..x.."
  ".#####....x...x."
  ".#####.xx.xxxxx."
  "................"
  ".......xx......."
  "................"};

constexpr Mark DOWN = {
  "down",
  "................"
  "...........##..."
  ".........####..."
  ".......######..."
  ".....########..."
  "...##########..."
  "................"
  "x.x.x.x.x.x.x.x."
  "x.x.x.x.x.x.x.x."
  "................"
  "...#xxxxxxxxx..."
  ".....xx.....x..."
  ".......xx...x..."
  ".........xx.x..."
  "...........xx..."
  "................"};

const Flag filed = VIEWS::MARKS::offer(::ACROSS) && VIEWS::MARKS::offer(::DOWN);

}  // namespace
