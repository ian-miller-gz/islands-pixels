// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.reduce.summed.hpp"

#include <cmath>

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;

constexpr Float WEIGHT = 64.0f, HALF = 0.5f;
constexpr Word FARTHEST =
  REDUCE::apart({0, 0, 0}, {PALETTE::WHOLE, PALETTE::WHOLE, PALETTE::WHOLE});

auto weighted() -> Vector<std::uint16_t> {
  Vector<std::uint16_t> weights;
  for (Word apart = 0; apart <= ::FARTHEST; ++apart)
    weights.push_back(
      std::uint16_t(::WEIGHT * std::sqrt(std::sqrt(Float(apart))) + ::HALF));
  return weights;
}

}  // namespace

auto PIXELS::CONVERT::REDUCE::weights() -> const std::uint16_t* {
  static const auto weights = ::weighted();
  return weights.data();
}
