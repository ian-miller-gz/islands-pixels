// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.hpp"

namespace PIXELS::PICTURE {

enum Kind { LAID, STACKED, FRAMED, SELECTED, PIECED, SWATCHED, GRIDDED };

struct Edit {
  Kind kind = LAID;
  Picture before, after;
  Cell corner;
};

auto edit(Kind kind, const Picture &before, Picture after) -> Edit;

auto none(const Edit &edit) -> Flag;

struct Touch {
  Whole layer = 0;
  Vector<Whole> tiles;
};

auto touched(const Picture &before, const Picture &after) -> Vector<Touch>;

}  // namespace PIXELS::PICTURE
