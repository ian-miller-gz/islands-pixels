// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.hpp"

namespace PIXELS::COMPOSITE::JOIN {

constexpr Whole ROUNDING = 3;

enum Refusal { NONE, HIDDEN, LOCKED, NOTHING };

struct Answer {
  Refusal refusal = NONE;
  Whole layer = 0;
  Vector<Whole> layers;
};

auto down(const PICTURE::Picture &picture, Whole layer) -> Answer;

auto flat(const PICTURE::Picture &picture) -> Answer;

struct Work {
  PICTURE::Picture before, joined;
  Whole from = 0, to = 0;
  Whole next = 0;
  Vector<PICTURE::Patch> patches;
  Flag altered = false;
  PICTURE::Edit edit;
};

auto begin(const PICTURE::Picture &picture, const Vector<Whole> &layers)
  -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto done(Work &work) -> PICTURE::Edit;

auto altered(const Work &work) -> Flag;

}  // namespace PIXELS::COMPOSITE::JOIN
