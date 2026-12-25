// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.stages.hpp"

namespace PIXELS::CONVERT::STAGES {

constexpr auto rows(Whole w) -> Whole {
  constexpr Whole PIXELS = 1U << 16U;
  return w < PIXELS ? PIXELS / w : 1;
}

using Stage = Flag (*)(Work &work);

auto read(Work &work, const Raster &raster) -> Flag;

auto sized(Work &work) -> Flag;

auto counted(Work &work) -> Flag;
auto chosen(Work &work) -> Flag;

auto given(Work &work) -> Flag;
auto matched(Work &work) -> Flag;

auto told(Work &work) -> Flag;

}  // namespace PIXELS::CONVERT::STAGES
