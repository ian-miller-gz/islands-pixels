// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.halves.hpp"

namespace PIXELS::COMPOSITE {

auto covering(const PICTURE::Tile &tile, PICTURE::Size inside) -> Flag;

auto solid(const PICTURE::Pixels &pixels, Whole times) -> Halves;

}  // namespace PIXELS::COMPOSITE
