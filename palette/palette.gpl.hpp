// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.hpp"

namespace PIXELS::PALETTE::GPL {

struct Read {
  Palette palette;
  Whole passed = 0;
};

auto met(const Vector<String> &lines) -> Flag;

auto read(const Vector<String> &lines) -> Read;

auto written(const Palette &palette) -> String;

auto renamed(const String &text, const String &name) -> String;

}  // namespace PIXELS::PALETTE::GPL
