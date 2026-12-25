// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::VIEWS::SURFACE {

void fade(Whole document, Whole layer);

namespace GET {

auto fades(Whole document) -> Flag;

auto faded() -> Whole;

}  // namespace GET

}  // namespace PIXELS::VIEWS::SURFACE
