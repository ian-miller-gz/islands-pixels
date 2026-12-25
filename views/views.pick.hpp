// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::VIEWS::PICK {

constexpr STRING::Hot NAME = "pick";

void choose(Flag aimed);

namespace GET {

auto aimed() -> Flag;

auto picks(Flag alt) -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::PICK
