// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "palette.oklab.hpp"

namespace PIXELS::PALETTE::OKLAB {

constexpr Whole LANES = 8;
using Lane = std::array<Float, LANES>;

struct Lights {
  Lane red{}, green{}, blue{};
};

struct Labs {
  Lane l{}, a{}, b{};
};

auto labs(const Lights &lights) -> Labs;

}  // namespace PIXELS::PALETTE::OKLAB
