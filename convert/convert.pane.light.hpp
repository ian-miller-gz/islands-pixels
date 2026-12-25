// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.light.hpp"

namespace PIXELS::CONVERT::PANE {

constexpr Float HALF = 0.5f;

struct alignas(4 * sizeof(Float)) Light {
  Float red = 0.0f, green = 0.0f, blue = 0.0f, alpha = 0.0f;
};
using Line = Vector<Light>;

inline void add(Light &sum, const Light &part, Float share) {
  sum.red += part.red * share;
  sum.green += part.green * share;
  sum.blue += part.blue * share;
  sum.alpha += part.alpha * share;
}

inline auto light(const PICTURE::Colour &colour, const LIGHT::Level *levels)
  -> Light {
  const Float alpha = colour.alpha;
  return {
    Float(levels[colour.red]) * alpha, Float(levels[colour.green]) * alpha,
    Float(levels[colour.blue]) * alpha, alpha};
}

inline auto shade(
  const Light &sum, Float area, const PALETTE::Channel *channels)
  -> PICTURE::Colour {
  if (sum.alpha <= 0.0f) return {};
  const Float by = 1.0f / sum.alpha;
  const Integer red = Integer(sum.red * by + HALF);
  const Integer green = Integer(sum.green * by + HALF);
  const Integer blue = Integer(sum.blue * by + HALF);
  return {
    channels[red], channels[green], channels[blue],
    PICTURE::Channel(Integer(sum.alpha / area + HALF))};
}

}  // namespace PIXELS::CONVERT::PANE
