// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.light.hpp"

namespace PIXELS::PALETTE::OKLAB {

struct Lab {
  Float l = 0.0f, a = 0.0f, b = 0.0f;
};

auto lab(const LIGHT::Light &light) -> Lab;

auto light(const Lab &lab) -> LIGHT::Light;

constexpr auto apart(const Lab &one, const Lab &other) -> Float {
  const Float l = one.l - other.l, a = one.a - other.a, b = one.b - other.b;
  return l * l + a * a + b * b;
}

}  // namespace PIXELS::PALETTE::OKLAB
