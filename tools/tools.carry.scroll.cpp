// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.carry.hpp"

namespace {
using namespace PIXELS::TOOLS::CARRY;

auto drawn(const Slot &list, Float row, Float y) -> Integer {
  const Float top = y - list.y, foot = list.y + list.h - y;
  if (top < row && top <= foot) return -1;
  return foot < row ? 1 : 0;
}

}  // namespace

auto PIXELS::TOOLS::CARRY::scrolled(
  Pace &pace, Float seconds, const Slot &list, Float row, Point at) -> Integer {
  const Integer toward = ::drawn(list, row, at.y);
  if (toward == 0) {
    pace = {};
    return 0;
  }
  pace.waited += seconds;
  const Float due = pace.going ? BEAT : REST;
  if (pace.waited < due) return 0;
  pace = {pace.waited - due, true};
  return toward;
}
