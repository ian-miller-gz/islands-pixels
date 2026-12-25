// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.hpp"

namespace PIXELS::COMPOSITE {

struct Change {
  Vector<Whole> tiles;
  Flag aimed = false;
};

auto changed(const PICTURE::Picture &before, const PICTURE::Picture &after)
  -> Change;

}  // namespace PIXELS::COMPOSITE
