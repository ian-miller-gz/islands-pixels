// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../palette.hpp"

namespace PIXELS::COMMANDS {

auto inked(const String &said) -> std::optional<PALETTE::Colour>;

}  // namespace PIXELS::COMMANDS
