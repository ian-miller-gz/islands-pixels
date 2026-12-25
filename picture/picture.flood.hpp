// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "picture.mask.hpp"

namespace PIXELS::PICTURE::FLOOD {

using Open = std::function<const Rows &(Whole tile)>;

struct Flood {
  Size size;
  Flag corners = false;
  Map<Whole, Rows> owed;
  Vector<Whole> waiting;
  Whole next = 0;
  Mask found;
};

auto create(Size size, Flag corners) -> Flood;

void reach(Flood &flood, Whole tile, const Rows &rows);

auto turn(Flood &flood, const Open &open, Whole tiles) -> Flag;

}  // namespace PIXELS::PICTURE::FLOOD
