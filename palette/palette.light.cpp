// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <cmath>

#include "palette.light.hpp"

namespace {
using namespace PIXELS;
using PALETTE::Channel;

constexpr Whole VALUES = PALETTE::WHOLE + 1;
constexpr Float KNEE = 0.04045f, SLOPE = 12.92f, POWER = 2.4f;
constexpr Float OFFSET = 0.055f, HALF = 0.5f;

auto decoded(Float value) -> Float {
  if (value <= ::KNEE) return value / ::SLOPE;
  return std::pow((value + ::OFFSET) / (1.0f + ::OFFSET), ::POWER);
}

template <Whole COUNT>
auto table(Float shift) -> std::array<Float, COUNT> {
  std::array<Float, COUNT> values{};
  for (Whole value = 0; value < COUNT; ++value)
    values[value] = ::decoded((Float(value) + shift) / Float(PALETTE::WHOLE));
  return values;
}

auto linear(Channel value) -> Float {
  static const auto values = ::table<::VALUES>(0.0f);
  return values[value];
}

auto encoded(Float value) -> Channel {
  static const auto middles = ::table<::VALUES - 1>(::HALF);
  return Channel(std::ranges::upper_bound(middles, value) - middles.begin());
}

}  // namespace

auto PIXELS::PALETTE::LIGHT::light(Colour colour) -> Light {
  return {::linear(colour.red), ::linear(colour.green), ::linear(colour.blue)};
}

auto PIXELS::PALETTE::LIGHT::colour(const Light &light, Channel alpha)
  -> Colour {
  return {
    ::encoded(light.red), ::encoded(light.green), ::encoded(light.blue), alpha};
}
