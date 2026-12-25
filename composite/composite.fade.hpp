// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.hpp"

namespace PIXELS::COMPOSITE::FADE {

auto at(const PICTURE::Picture &picture, Whole layer, PICTURE::Channel opacity)
  -> PICTURE::Picture;

auto alike(
  const PICTURE::Picture &one, const PICTURE::Picture &other, Whole layer)
  -> Flag;

auto knots(const PICTURE::Picture &picture, Whole layer)
  -> Vector<PICTURE::Channel>;

struct Step {
  Whole knot = 0;
  Float part = 0.0f;
};

auto step(const Vector<PICTURE::Channel> &knots, PICTURE::Channel opacity)
  -> Step;

}  // namespace PIXELS::COMPOSITE::FADE
