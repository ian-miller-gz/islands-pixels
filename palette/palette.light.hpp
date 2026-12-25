// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.hpp"

namespace PIXELS::PALETTE::LIGHT {

struct Light {
  Float red = 0.0f, green = 0.0f, blue = 0.0f;
};

auto light(Colour colour) -> Light;

auto colour(const Light &light, Channel alpha) -> Colour;

}  // namespace PIXELS::PALETTE::LIGHT
