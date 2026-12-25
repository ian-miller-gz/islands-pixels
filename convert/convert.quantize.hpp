// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "convert.colours.hpp"
#include "convert.share.hpp"

namespace PIXELS::CONVERT::QUANTIZE {

constexpr Whole LEAST = 2, MOST = PALETTE::MOST;
constexpr Whole ROUNDS = 20;

using Exact = double;

struct Point {
  PALETTE::OKLAB::Lab lab;
  Exact count = 0;
};

struct Cut {
  Whole axis = 0, before = 0;
  Exact fall = 0;
};

struct Box {
  Whole from = 0, count = 0;
  Cut cut;
};

struct Near {
  Word place = 0;
  Float apart = 0.0f;
  Float other = 0.0f;
};

struct Making {
  Vector<Point> points;
  Vector<Near> nears;
  Float strayed = 0.0f;
  Whole count = 0;
  std::array<Vector<Word>, 3> orders;
  Vector<Box> boxes;
  Vector<PALETTE::OKLAB::Lab> centres;
  Vector<Flag> worn;
  Exact error = 0;
  Whole round = 0, stage = 0;
};

auto make(const COLOURS::Colours &colours, Whole count) -> Making;

auto turn(Making &making, const Share &share = each) -> Flag;

auto done(const Making &making) -> PALETTE::Palette;

}  // namespace PIXELS::CONVERT::QUANTIZE
