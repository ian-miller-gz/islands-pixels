// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>

#include "../palette.hpp"

namespace PIXELS::CONVERT::LIGHT {

using Level = std::uint16_t;

auto level(PALETTE::Channel channel) -> Level;

auto channel(Level level) -> PALETTE::Channel;

auto levels() -> const Level *;

auto channels() -> const PALETTE::Channel *;

}  // namespace PIXELS::CONVERT::LIGHT
