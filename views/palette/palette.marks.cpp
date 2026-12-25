// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.internal.hpp"

namespace {
using namespace PIXELS::VIEWS;

constexpr MARKS::Mark SWAP = {
  "swap",
  "................"
  "................"
  "..........#....."
  "..........##...."
  "..###########..."
  "..###########..."
  "..........##...."
  "..........#....."
  ".....#.........."
  "....##.........."
  "...###########.."
  "...###########.."
  "....##.........."
  ".....#.........."
  "................"
  "................"};

const Flag filed = MARKS::offer(::SWAP);

}  // namespace
