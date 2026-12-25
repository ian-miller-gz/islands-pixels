// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "palette.oklab.hpp"

namespace PIXELS::PALETTE::OKLAB {

using Triple = std::array<Float, 3>;
using Matrix = std::array<Triple, 3>;

constexpr Matrix CONES = {
  {{0.4122214708f, 0.5363325363f, 0.0514459929f},
   {0.2119034982f, 0.6806995451f, 0.1073969566f},
   {0.0883024619f, 0.2817188376f, 0.6299787005f}}};
constexpr Matrix AXES = {
  {{0.2104542553f, 0.7936177850f, -0.0040720468f},
   {1.9779984951f, -2.4285922050f, 0.4505937099f},
   {0.0259040371f, 0.7827717662f, -0.8086757660f}}};

}  // namespace PIXELS::PALETTE::OKLAB
