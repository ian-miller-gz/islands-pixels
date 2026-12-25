// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../palette.hpp"

namespace PIXELS::VIEWS::FOOT {

enum Reading { PLACE, COLOUR, SIZE, ZOOM };

enum Rank { TOLD, WORKING, ALARM };

void say(Reading reading, const String &text);

auto written(PALETTE::Colour colour) -> String;

void note(Rank rank, const String &id, const Vector<String> &parts = {});

void lower(Rank rank);

namespace GET {

auto note() -> const String &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::FOOT
