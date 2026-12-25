// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.quantize.hpp"
#include "convert.quantize.match.hpp"
#include "convert.reduce.hpp"
#include "convert.share.hpp"

namespace PIXELS::CONVERT::STAGES {

enum Wear { COUNT, CHOSEN, ALL };

struct Ask {
  Whole source = 0;
  REDUCE::Choice size;
  Wear wear = COUNT;
  Whole count = 16;
  PALETTE::Palette palette;
  QUANTIZE::Choice dither;
  auto operator==(const Ask &) const -> Flag = default;
};

struct Result {
  Ask ask;
  Source made;
  PALETTE::Palette palette;
  Whole worn = 0;
};

struct Kept {
  Ask ask;
  Held small;
  Whole count = 0;
  PALETTE::Palette palette;
};

struct Work {
  std::shared_ptr<const Source> source;
  Ask ask;
  Kept kept;
  Whole stage = 0, row = 0;
  Share share;
  Vector<REDUCE::Work> sizes;
  COLOURS::Colours colours;
  QUANTIZE::Making palette;
  Vector<QUANTIZE::Matching> matchings;
  Result result;
};

auto begin(
  std::shared_ptr<const Source> source, const Ask &ask, const Kept &kept,
  Share share = each) -> Work;

auto turn(Work &work) -> Flag;

auto kept(const Work &work) -> Kept;

auto done(Work &work) -> Result;

}  // namespace PIXELS::CONVERT::STAGES
