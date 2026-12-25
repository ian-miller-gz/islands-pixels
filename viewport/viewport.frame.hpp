// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <array>

#include "viewport.hpp"

namespace PIXELS::VIEWPORT::FRAME {

using Frame = PICTURE::FRAME::Frame;
using Side = PICTURE::FRAME::Side;

constexpr Float REACH = 10.0f;
constexpr Float NARROW = 60.0f;
constexpr Float KNOB = 8.0f;
constexpr Whole PARTS = 4, KNOBS = 8;

struct Grip {
  Flag held = false;
  Side side;
};

auto grip(const Frame &frame, Point at, Float unit) -> Grip;

auto dimmed(const Frame &frame, Size picture) -> std::array<Window, PARTS>;

auto knobs(const Frame &frame, Float unit) -> std::array<Window, KNOBS>;

auto nearest(Point at) -> Cell;

}  // namespace PIXELS::VIEWPORT::FRAME
