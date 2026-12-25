// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.panel.hpp"

#include <algorithm>

auto PIXELS::TOOLS::PANEL::tall(Float options) -> Float {
  return options > 0.0f ? OPTIONS + options + FOOT : OPTIONS;
}

auto PIXELS::TOOLS::PANEL::inside(Spot spot, const Room &room, Float tall)
  -> Spot {
  const Float west = std::max(room.w - WIDE, 0.0f);
  const Float foot = std::max(room.h - tall, room.top);
  return {std::clamp(spot.x, 0.0f, west), std::clamp(spot.y, room.top, foot)};
}

auto PIXELS::TOOLS::PANEL::docked(const Room &room) -> Spot {
  return {std::clamp(room.w - WIDE, 0.0f, AIR), room.top};
}

auto PIXELS::TOOLS::PANEL::given(Flag docked) -> Float {
  return docked ? WIDE + AIR : 0.0f;
}
