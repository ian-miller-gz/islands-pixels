// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.quantize.grid.hpp"
#include "convert.raster.hpp"

namespace PIXELS::CONVERT::QUANTIZE {

struct Ranks {
  Whole side = 0;
  Vector<Whole> rank;
  auto operator==(const Ranks &) const -> Flag = default;
};

auto squares(Whole side) -> Ranks;

enum Dither { NONE, ORDERED, DIFFUSION };

constexpr Whole STRENGTHS[] = {0, 50, 75};
constexpr Whole FULL = 100;

struct Choice {
  Dither dither = NONE;
  Ranks ranks;
  Whole strength = STRENGTHS[ORDERED];
  auto operator==(const Choice &) const -> Flag = default;
};

using Chosen = std::array<PALETTE::Channel, PALETTE::OKLAB::LANES>;
using Choices = Vector<Chosen>;

struct Kept {
  Vector<Word> colours;
  Vector<PALETTE::Channel> chosen;
  Choices choices;
};

using Owed = Vector<PALETTE::LIGHT::Light>;

struct Matching {
  Held source;
  Choice choice;
  Float strength = 0.0f;
  Whole levels = 1;
  Vector<PICTURE::Colour> swatches;
  Vector<PALETTE::LIGHT::Light> lights;
  Grid grid;
  Kept kept;
  Owed here, below;
  Rows rows;
  Whole row = 0;
  Raster made;
};

auto match(
  Held source, const PALETTE::Palette &palette, const Choice &choice,
  const Rows &rows = {}) -> Matching;

auto turn(Matching &matching, Whole rows) -> Flag;

auto done(Matching &matching) -> Raster;

}  // namespace PIXELS::CONVERT::QUANTIZE
