// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.flood.hpp"

namespace PIXELS::PICTURE::SEARCH {

struct Choice {
  Whole tolerance = 0;
  Flag every = false;
  Flag corners = false;
};

using Reader = std::function<Tile(Whole tile)>;

struct Work {
  Size size;
  Reader reader;
  Cell at;
  Choice choice;
  Selection wall;
  Flag begun = false;
  Colour pressed;
  Map<Whole, Rows> open;
  FLOOD::Flood flood;
  Whole next = 0;
};

auto begin(
  Size size, Reader reader, Cell at, const Choice &choice, Selection wall)
  -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto done(Work &work) -> Mask;

}  // namespace PIXELS::PICTURE::SEARCH
