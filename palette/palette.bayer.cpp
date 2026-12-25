// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.bayer.hpp"

auto PIXELS::PALETTE::BAYER::rank(Whole side, Whole x, Whole y) -> Whole {
  Whole rank = 0;
  for (Whole bit = 1; bit < side; bit *= 2) {
    const Flag right = (x & bit) != 0, low = (y & bit) != 0;
    rank = rank * 4 + (right != low ? 2 : 0) + (low ? 1 : 0);
  }
  return rank;
}
