// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>

#include "commands.spiral.hpp"

namespace {
constexpr Float WHOLE = 2.0f * std::numbers::pi_v<Float>;
}  // namespace

auto PIXELS::COMMANDS::spiral(PICTURE::Size size, Whole tip, Whole apart)
  -> Spiral {
  const Integer half = Integer(tip) / 2;
  const PICTURE::Cell middle{
    Integer(size.w) / 2 - half, Integer(size.h) / 2 - half};
  return {
    .middle = middle,
    .at = middle,
    .pitch = std::max(Float(tip) / 2.0f, 1.0f),
    .apart = std::max(Float(apart), 1.0f)};
}

auto PIXELS::COMMANDS::next(Spiral &spiral) -> PICTURE::Cell {
  const auto reach = [&] { return spiral.pitch * spiral.turned / ::WHOLE; };
  spiral.turned += spiral.apart / std::max(reach(), spiral.pitch);
  const Float far = reach();
  spiral.at = {
    spiral.middle.x + std::lround(far * std::cos(spiral.turned)),
    spiral.middle.y + std::lround(far * std::sin(spiral.turned))};
  return spiral.at;
}
