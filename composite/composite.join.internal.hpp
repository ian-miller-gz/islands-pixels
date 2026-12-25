// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.join.hpp"
#include "composite.sheet.hpp"

namespace PIXELS::COMPOSITE::JOIN {

auto moved(
  const Work &work, Whole tile, const Stack &joined, const PICTURE::Tile &made)
  -> Flag;

}  // namespace PIXELS::COMPOSITE::JOIN
