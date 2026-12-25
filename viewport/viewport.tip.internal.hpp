// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "viewport.tip.hpp"

namespace PIXELS::VIEWPORT::TIP {

struct Band {
  Float west = 0.0f, east = 0.0f, north = 0.0f, south = 0.0f;
};

auto bands(const PICTURE::Tip &tip, Float scale) -> Vector<Band>;

struct Side {
  Float at = 0.0f, above = 0.0f, below = 0.0f;
  Float north = 0.0f, south = 0.0f;
};

void trace(Edge &edge, const Side &side, Float mirror);

void add(Vector<Window> &line, Float x, Float y, Float w, Float h);

}  // namespace PIXELS::VIEWPORT::TIP
