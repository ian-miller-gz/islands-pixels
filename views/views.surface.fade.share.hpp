// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.surface.fade.internal.hpp"

namespace PIXELS::VIEWS::SURFACE::FADE {

struct Share {
  Whole stamp = 0, level = 0;
  Whole from = 0;
  Vector<PICTURE::Picture> pictures;
  Vector<Whole> tiles;
  COMPOSITE::Flat flat;
  Vector<Vector<Made>> rows;
};

auto shared(const Sheet &sheet, Whole share) -> Share;

auto turned(Share &share) -> Flag;

void landed(Share &share);

}  // namespace PIXELS::VIEWS::SURFACE::FADE
