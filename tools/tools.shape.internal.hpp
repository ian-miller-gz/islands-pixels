// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.shape.hpp"

namespace PIXELS::TOOLS::SHAPE {

struct Span {
  Integer from = 0, to = 0;
};

struct Band {
  Span whole, hole;
};

auto masked(const Vector<Band> &bands, Integer north, PICTURE::Size size)
  -> PICTURE::Mask;

auto held(PICTURE::Cell cell) -> PICTURE::Cell;

}  // namespace PIXELS::TOOLS::SHAPE
