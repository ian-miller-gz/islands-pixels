// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../dress.hpp"

namespace PIXELS::VIEWS::DRESS {

constexpr Float PERIOD = 1.0f;

void open();

void choose(PIXELS::DRESS::Shade shade);

void follow();

namespace GET {

auto state() -> PIXELS::DRESS::State;

auto waiting() -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::DRESS
