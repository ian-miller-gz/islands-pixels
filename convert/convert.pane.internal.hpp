// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>

#include "convert.pane.hpp"
#include "convert.reduce.hpp"

namespace PIXELS::CONVERT::PANE {

struct Axis {
  std::int64_t shown = 0;
  std::int64_t whole = 0;
  std::int64_t length = 0;
  Integer corner = 0;
  Whole copy = 0;
};

struct Cover {
  Whole from = 0;
  Vector<REDUCE::Span> spans;
};

auto cover(const Axis &axis, Whole side) -> Cover;

struct Copy {
  const Raster &raster;
  Axis across, down;
};

auto chosen(const Source &source, SIZE::Sides made, const Look &look) -> Copy;

auto mean(const Raster &copy, const Cover &across, const Cover &down) -> Raster;

struct Covered {
  Copy copy;
  Cover across, down;
};

auto covered(const Source &source, SIZE::Sides made, const Look &look)
  -> Covered;

auto moved(const Covered &now, const Covered &last, const Raster &image)
  -> Raster;

auto corner(Float middle, Whole step, Whole side) -> Integer;

}  // namespace PIXELS::CONVERT::PANE
