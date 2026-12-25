// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>

#include "convert.size.hpp"

namespace PIXELS::CONVERT::REDUCE {

enum Way { AVERAGE, DETAIL, NEAREST };

struct Choice {
  SIZE::Sides sides;
  Way way = AVERAGE;
  Flag soft = false;
  auto operator==(const Choice &) const -> Flag = default;
};

struct Span {
  Whole from = 0, count = 0, first = 0, middle = 0, last = 0;
};

struct Sum {
  std::uint64_t red = 0, green = 0, blue = 0;
  std::uint64_t heft = 0;
  std::uint64_t alpha = 0;
};

struct Pass {
  Vector<Span> down;
  Whole read = 0, made = 0;
  Vector<Sum> sums;
  Raster raster;
};

struct Work {
  Held source;
  Choice choice;
  Whole from = 0;
  Vector<Span> across;
  Pass mean;
  Vector<PICTURE::Colour> shades;
  Pass made;
};

auto begin(Held source, const Choice &choice, const Rows &rows = {}) -> Work;

auto turn(Work &work, Whole rows) -> Flag;

auto done(Work &work) -> Raster;

}  // namespace PIXELS::CONVERT::REDUCE
