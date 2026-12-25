// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.tiles.hpp"

namespace PIXELS::PICTURE::SOLID {

auto laid(const Colour *top, Colour *under, Row chosen, Flag &changed) -> Flag;

}  // namespace PIXELS::PICTURE::SOLID
