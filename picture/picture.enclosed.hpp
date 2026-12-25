// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.flood.hpp"

namespace PIXELS::PICTURE::ENCLOSED {

struct Work {
  Size size;
  Window frame;
  Mask path;
  FLOOD::Flood outside;
};

auto begin(const Vector<Cell> &closed, Size size) -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto done(const Work &work) -> Mask;

}  // namespace PIXELS::PICTURE::ENCLOSED
