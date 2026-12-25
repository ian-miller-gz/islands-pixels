// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/viewports.hpp>

namespace PIXELS::VIEWS::ROOM {

constexpr Float AIR = 8.0f;
constexpr Float WEST = 240.0f;
constexpr Float FOOT = 20.0f;

struct Box {
  Float x = 0.0f, y = 0.0f, w = 0.0f, h = 0.0f;
};

auto placed(const Box &box) -> GFX::Viewport;

auto boxed(const GFX::Viewport &viewport) -> Box;

auto wide(const String &text, Float size) -> Float;

auto cut(const String &text, Float size, Float room) -> String;

namespace GET {

auto window() -> Box;

auto top() -> Float;

}  // namespace GET

}  // namespace PIXELS::VIEWS::ROOM
