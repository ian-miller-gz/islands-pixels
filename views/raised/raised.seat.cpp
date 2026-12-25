// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.seat.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PIXELS::VIEWS;
using ROOM::Box;

constexpr Float AIR = 4.0f;

auto inward(Float at, Float size, Float from, Float room) -> Float {
  return std::max(std::min(at, from + room - size), from);
}

auto beside(const Box &control, Float wide, Float deep, const Box &whole)
  -> Box {
  const Float below = control.y + control.h + ::AIR;
  const Float above = control.y - ::AIR - deep;
  const Flag under = below + deep <= whole.y + whole.h || above < whole.y;
  return {control.x, under ? below : above, wide, deep};
}

auto column(const Box &control, Float, Float deep, const Box &) -> Box {
  return {control.x, control.y - deep, control.w, deep};
}

auto centred(const Box &, Float wide, Float deep, const Box &whole) -> Box {
  return {
    whole.x + (whole.w - wide) / 2, whole.y + (whole.h - deep) / 2, wide, deep};
}

using Placed = auto (*)(const Box &, Float, Float, const Box &) -> Box;
constexpr Placed SEATS[] = {::beside, ::column, ::centred};

}  // namespace

auto PIXELS::VIEWS::RAISED::seat(
  const Box &control, Float wide, Float deep, const Box &whole, Seat seat)
  -> Box {
  Box box = ::SEATS[seat](control, wide, deep, whole);
  box.x = std::round(box.x);
  box.y = std::round(box.y);
  return within(box, whole);
}

auto PIXELS::VIEWS::RAISED::within(const Box &box, const Box &whole) -> Box {
  return {
    ::inward(box.x, box.w, whole.x, whole.w),
    ::inward(box.y, box.h, whole.y, whole.h), box.w, box.h};
}
