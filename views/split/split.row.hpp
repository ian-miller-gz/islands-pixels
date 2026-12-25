// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::VIEWS::SPLIT {

constexpr Whole TABS = 8;
constexpr Float APART = 2.0f;

struct Place {
  Whole tab = 0;
  Float x = 0.0f, w = 0.0f;
};

auto rowed(const Vector<Float> &wants, Whole front, Float room, Float more)
  -> Vector<Place>;

}  // namespace PIXELS::VIEWS::SPLIT
