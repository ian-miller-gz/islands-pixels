// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../../convert.hpp"
#include "palette.internal.hpp"

namespace PIXELS::VIEWS::PALETTE::FEWER {

struct Work {
  Vector<PICTURE::Tiles> layers;
  Whole layer = 0, tile = 0;
  PIXELS::CONVERT::COLOURS::Colours colours;
  std::optional<PIXELS::CONVERT::QUANTIZE::Making> making;
};

auto begin(const PICTURE::Picture &picture) -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto done(const Work &work) -> Vector<PIXELS::PALETTE::Swatch>;

}  // namespace PIXELS::VIEWS::PALETTE::FEWER
