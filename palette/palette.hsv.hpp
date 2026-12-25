// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.hpp"

namespace PIXELS::PALETTE::HSV {

constexpr Float ROUND = 360.0f;
constexpr Float HUNDRED = 100.0f;

struct Mix {
  Float hue = 0.0f, saturation = 0.0f, value = 0.0f;
  auto operator==(const Mix &) const -> Flag = default;
};

auto colour(const Mix &mix, Channel alpha) -> Colour;

auto mix(Colour colour, const Mix &kept) -> Mix;

auto square(Float across, Float down, const Mix &mix) -> Mix;

auto degrees(const Mix &mix) -> Whole;

auto percent(Float part) -> Whole;

}  // namespace PIXELS::PALETTE::HSV
