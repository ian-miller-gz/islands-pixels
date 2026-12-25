// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.hpp"

namespace PIXELS::JOURNAL {

struct Track {
  Flag begun = false;
  Vector<Whole> numbers;
  Whole done = 0;
  Whole base = 0;
};

void begin(Track &track, Whole standing);

void step(Track &track, Whole number, Whole base);

auto walk(Track &track, Whole standing) -> Flag;

auto standing(const Track &track) -> Whole;

}  // namespace PIXELS::JOURNAL
