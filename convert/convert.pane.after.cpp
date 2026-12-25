// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.pane.hpp"

auto PIXELS::CONVERT::PANE::after(const Source &made, const Look &look)
  -> Raster {
  return before(made, {made.full.w, made.full.h}, look);
}
