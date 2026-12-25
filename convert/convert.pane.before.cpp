// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "convert.pane.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using namespace PIXELS::CONVERT::PANE;

auto over(PICTURE::Colour colour, PICTURE::Colour under) -> PICTURE::Colour {
  const auto mixed = [&](Whole top, Whole low) {
    const Whole sum =
      top * colour.alpha + low * (PALETTE::WHOLE - colour.alpha);
    return PICTURE::Channel((sum + PALETTE::WHOLE / 2) / PALETTE::WHOLE);
  };
  return {
    mixed(colour.red, under.red), mixed(colour.green, under.green),
    mixed(colour.blue, under.blue), PALETTE::WHOLE};
}

void lay(
  Raster &pane, const Raster &image, Whole x, Whole y, const Dress &dress) {
  const PICTURE::Colour *from = image.pixels.data();
  for (Whole down = y; down < y + image.h; ++down)
    for (Whole across = x; across < x + image.w; ++across) {
      PICTURE::Colour &to = pane.pixels[down * pane.w + across];
      const PICTURE::Colour colour = *from++;
      const Whole square = across / dress.square + down / dress.square;
      to = colour.alpha == PALETTE::WHOLE
             ? colour
             : ::over(colour, square % 2 == 0 ? dress.light : dress.dark);
    }
}

auto alike(const Kept &kept, SIZE::Sides made, const Look &look) -> Flag {
  return !kept.image.pixels.empty() && kept.made == made &&
         kept.look.side == look.side && kept.look.stand.step == look.stand.step;
}

}  // namespace

auto PIXELS::CONVERT::PANE::before(
  const Source &source, SIZE::Sides made, const Look &look, Kept &kept)
  -> Raster {
  const auto &[stand, side, dress] = look;
  Raster pane{side, side, Vector<PICTURE::Colour>(side * side, dress.ground)};
  const Covered now = covered(source, made, look);
  const auto &[copy, across, down] = now;
  Raster image = ::alike(kept, made, look)
                   ? moved(now, covered(source, made, kept.look), kept.image)
                   : mean(copy.raster, across, down);
  ::lay(pane, image, across.from, down.from, dress);
  kept = {made, look, std::move(image)};
  return pane;
}

auto PIXELS::CONVERT::PANE::before(
  const Source &source, SIZE::Sides made, const Look &look) -> Raster {
  Kept none;
  return before(source, made, look, none);
}
