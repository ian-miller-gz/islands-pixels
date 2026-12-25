// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "palette.oklab.internal.hpp"

namespace {
using namespace PIXELS::PALETTE::OKLAB;

constexpr Matrix ROOTS = {
  {{1.0f, 0.3963377774f, 0.2158037573f},
   {1.0f, -0.1055613458f, -0.0638541728f},
   {1.0f, -0.0894841775f, -1.2914855480f}}};
constexpr Matrix LIGHTS = {
  {{4.0767416621f, -3.3077115913f, 0.2309699292f},
   {-1.2684380046f, 2.6097574011f, -0.3413193965f},
   {-0.0041960863f, -0.7034186147f, 1.7076147010f}}};

auto product(const Matrix &matrix, const Triple &by) -> Triple {
  Triple made{};
  for (Whole row = 0; row < made.size(); ++row)
    for (Whole column = 0; column < by.size(); ++column)
      made[row] += matrix[row][column] * by[column];
  return made;
}

}  // namespace

auto PIXELS::PALETTE::OKLAB::lab(const LIGHT::Light &light) -> Lab {
  Triple cones = ::product(CONES, {light.red, light.green, light.blue});
  for (Float &cone : cones) cone = std::cbrt(cone);
  const auto [l, a, b] = ::product(AXES, cones);
  return {l, a, b};
}

auto PIXELS::PALETTE::OKLAB::light(const Lab &lab) -> LIGHT::Light {
  Triple cones = ::product(::ROOTS, {lab.l, lab.a, lab.b});
  for (Float &cone : cones) cone = cone * cone * cone;
  const auto [red, green, blue] = ::product(::LIGHTS, cones);
  return {red, green, blue};
}
