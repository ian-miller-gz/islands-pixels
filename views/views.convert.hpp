// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../session.hpp"
#include "../tools.hpp"

namespace PIXELS::VIEWS::CONVERT {

struct Numbers {
  Whole longest = 64;
  PIXELS::CONVERT::SIZE::Sides sides;
  Flag locked = true;
  PIXELS::CONVERT::REDUCE::Way way = PIXELS::CONVERT::REDUCE::AVERAGE;
  Flag soft = false;
  PIXELS::CONVERT::STAGES::Wear wear = PIXELS::CONVERT::STAGES::COUNT;
  Whole count = 16;
  String palette;
  PIXELS::CONVERT::QUANTIZE::Dither dither = PIXELS::CONVERT::QUANTIZE::NONE;
  TOOLS::PATTERN::Kind kind = TOOLS::PATTERN::FOUR;
  Whole strengths[3] = {
    PIXELS::CONVERT::QUANTIZE::STRENGTHS[0],
    PIXELS::CONVERT::QUANTIZE::STRENGTHS[1],
    PIXELS::CONVERT::QUANTIZE::STRENGTHS[2]};
};

void import(const String &path);

void reduce();

enum Trial { WIDTH, COUNT, STRENGTH, PULL };
void trial(Trial trial, Whole asks);

namespace GET {

auto numbers() -> const Numbers &;

auto stand() -> const VIEWPORT::Stand &;

auto palette() -> String;

auto dither() -> String;

auto note() -> STRING::Hot;

auto trial() -> const Vector<Float> &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::CONVERT
