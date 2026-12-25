// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>

#include "convert.quantize.match.hpp"

namespace PIXELS::CONVERT::QUANTIZE {

inline auto with(
  const PALETTE::LIGHT::Light &light, const PALETTE::LIGHT::Light &other,
  Float times) -> PALETTE::LIGHT::Light {
  return {
    light.red + other.red * times, light.green + other.green * times,
    light.blue + other.blue * times};
}

inline auto held(const PALETTE::LIGHT::Light &light) -> PALETTE::LIGHT::Light {
  return {
    std::clamp(light.red, 0.0f, 1.0f), std::clamp(light.green, 0.0f, 1.0f),
    std::clamp(light.blue, 0.0f, 1.0f)};
}

auto nearest(Matching &matching, const PALETTE::LIGHT::Light &light) -> Whole;

void wear(Matching &matching, Whole place, Whole swatch);

void ordered(Matching &matching);
void diffused(Matching &matching);

}  // namespace PIXELS::CONVERT::QUANTIZE
