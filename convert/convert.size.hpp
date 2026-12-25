// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.raster.hpp"

namespace PIXELS::CONVERT::SIZE {

constexpr Whole READY[] = {16, 32, 64, 128, 256};

struct Sides {
  Whole w = 1, h = 1;
  auto operator==(const Sides &) const -> Flag = default;
};

auto across(Sides source, Whole h) -> Sides;

auto down(Sides source, Whole w) -> Sides;

auto longest(Sides source, Whole side) -> Sides;

auto held(Sides most, Sides sides) -> Sides;

}  // namespace PIXELS::CONVERT::SIZE
