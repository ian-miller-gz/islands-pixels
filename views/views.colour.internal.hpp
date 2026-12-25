// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../session.hpp"
#include "views.colour.hpp"

namespace PIXELS::VIEWS::COLOUR {

struct Standing {
  Subject subject;
  Mark first, mark;
  Flag stands = false, asked = false;
  Subject wanted;
  Frames frames;
  PIXELS::PALETTE::Colour told;
};

auto state() -> Standing &;

auto riders() -> Vector<Rider> &;

auto swatch(const Subject &subject) -> PIXELS::PALETTE::Swatch;

}  // namespace PIXELS::VIEWS::COLOUR
