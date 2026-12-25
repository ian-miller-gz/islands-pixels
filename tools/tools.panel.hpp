// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::TOOLS::PANEL {

constexpr Float WIDE = 240.0f, HEAD = 20.0f;
constexpr Float OPTIONS = 88.0f;
constexpr Float FOOT = 8.0f, AIR = 8.0f;

struct Spot {
  Float x = 0.0f, y = 0.0f;
  auto operator==(const Spot &) const -> Flag = default;
};

struct Room {
  Float w = 0.0f, h = 0.0f, top = 0.0f;
};

constexpr Spot FIRST = {24.0f, 84.0f};

auto tall(Float options) -> Float;

auto inside(Spot spot, const Room &room, Float tall) -> Spot;

auto docked(const Room &room) -> Spot;

auto given(Flag docked) -> Float;

}  // namespace PIXELS::TOOLS::PANEL
