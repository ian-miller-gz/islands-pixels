// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.hpp"

namespace PIXELS::PALETTE::HEX {

struct Read {
  Vector<Swatch> swatches;
  Whole passed = 0;
};

auto written(Colour colour, Flag clear) -> String;

auto written(const Palette &palette) -> String;

auto colour(const String &text, Colour &colour) -> Flag;

auto read(const String &text) -> Read;

auto listed(const Vector<String> &lines) -> Read;

}  // namespace PIXELS::PALETTE::HEX
