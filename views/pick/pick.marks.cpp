// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PIXELS;

constexpr VIEWS::MARKS::Mark PIPETTE = {
  "pick",
  "................"
  "...........xxx.."
  "..........x###x."
  ".......x.x####x."
  "......x##x####x."
  ".......x#####x.."
  "........x###x..."
  ".......x#x###x.."
  "......x#..x##x.."
  ".....x#..x#.x..."
  "....x#..x#x....."
  "...x#..x#x......"
  "..x#..x#x......."
  "..#..x#x........"
  "..####x........."
  "................"};

const Flag filed = VIEWS::MARKS::offer(::PIPETTE);

}  // namespace
