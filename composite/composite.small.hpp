// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.sum.hpp"

namespace PIXELS::COMPOSITE::SMALL {

struct Work {
  PICTURE::Picture picture;
  Whole side = 0, tile = 0;
  PICTURE::Size fit;
  Vector<Sum> sums;
};

auto begin(PICTURE::Picture picture, Whole side) -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto done(const Work &work) -> Vector<Byte>;

}  // namespace PIXELS::COMPOSITE::SMALL
