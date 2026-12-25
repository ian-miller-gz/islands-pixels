// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "viewport.hpp"

namespace PIXELS::VIEWPORT::TIP {

constexpr Float NARROW = 4.0f;
constexpr Float ARM = 5.0f;
constexpr Float GAP = 3.0f;

struct Edge {
  Vector<Window> dark;
  Vector<Window> light;
};

auto edge(const PICTURE::Tip &tip, Float scale) -> Edge;

}  // namespace PIXELS::VIEWPORT::TIP
