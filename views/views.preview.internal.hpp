// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.preview.hpp"

namespace PIXELS::VIEWS::PREVIEW {

struct Kept {
  Whole chosen = VIEWPORT::PREVIEW::SIZES[0];
  Whole document = 0;
  VIEWPORT::Point middle;
  VIEWPORT::Point canvas;
};

auto kept(Whole region) -> Kept &;

auto size(Whole region) -> VIEWPORT::Size;

}  // namespace PIXELS::VIEWS::PREVIEW
