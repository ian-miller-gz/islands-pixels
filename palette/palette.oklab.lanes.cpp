// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.oklab.lanes.hpp"

#include <bit>
#include <cstdint>

#include "palette.oklab.internal.hpp"

namespace {
using namespace PIXELS::PALETTE::OKLAB;

using Bits = std::int32_t;
constexpr Float THIRD = 1.0f / 3;
constexpr Bits REST = std::bit_cast<Bits>(1.0f) / 3 * 2;
constexpr Float LEAST = 1e-21f;

constexpr auto nearer(Float root, Float value) -> Float {
  const Float cube = root * root * root;
  return root * (cube + value + value) / (cube + cube + value);
}

constexpr auto root(Float value) -> Float {
  const Float held = value < ::LEAST ? ::LEAST : value;
  const Float first = std::bit_cast<Float>(
    Bits(Float(std::bit_cast<Bits>(held)) * ::THIRD) + ::REST);
  return ::nearer(::nearer(first, held), held);
}

constexpr auto product(const Triple &by, Float one, Float two, Float three)
  -> Float {
  return by[0] * one + by[1] * two + by[2] * three;
}

}  // namespace

auto PIXELS::PALETTE::OKLAB::labs(const Lights &lights) -> Labs {
  const auto &[red, green, blue] = lights;
  Labs labs;
  for (Whole at = 0; at < LANES; ++at) {
    const Float l = ::root(::product(CONES[0], red[at], green[at], blue[at]));
    const Float m = ::root(::product(CONES[1], red[at], green[at], blue[at]));
    const Float s = ::root(::product(CONES[2], red[at], green[at], blue[at]));
    labs.l[at] = ::product(AXES[0], l, m, s);
    labs.a[at] = ::product(AXES[1], l, m, s);
    labs.b[at] = ::product(AXES[2], l, m, s);
  }
  return labs;
}
