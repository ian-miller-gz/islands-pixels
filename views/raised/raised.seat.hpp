// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.room.hpp"

namespace PIXELS::VIEWS::RAISED {

enum Seat { BESIDE, COLUMN, CENTRE };

auto seat(
  const ROOM::Box &control, Float wide, Float deep, const ROOM::Box &whole,
  Seat seat) -> ROOM::Box;

auto within(const ROOM::Box &box, const ROOM::Box &whole) -> ROOM::Box;

}  // namespace PIXELS::VIEWS::RAISED
