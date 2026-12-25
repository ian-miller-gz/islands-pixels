// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.draft.hpp"

namespace PIXELS::TOOLS::FILL {

constexpr Whole MOST = 255;

struct Choice {
  Whole tolerance = 0;
  Flag every = false;
  Flag corners = false;
  Flag shown = false;
  auto operator==(const Choice &) const -> Flag = default;
};

struct Work {
  PICTURE::Picture picture;
  PICTURE::Colour colour;
  PICTURE::SEARCH::Work search;
  DRAFT::Draft draft;
  Flag found = false, made = false;
  Whole laid = 0;
  PICTURE::Edit edit;
};

auto begin(
  const PICTURE::Picture &picture, PICTURE::Cell at, const Choice &choice,
  PICTURE::Colour colour) -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto done(Work &work) -> PICTURE::Edit;

}  // namespace PIXELS::TOOLS::FILL
