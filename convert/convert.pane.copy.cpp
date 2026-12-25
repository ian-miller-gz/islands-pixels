// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.pane.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using namespace PIXELS::CONVERT::PANE;
using Part = std::int64_t;

auto copied(
  const Source &source, Whole halved, SIZE::Sides made, const Look &look)
  -> Copy {
  const auto &[stand, side, dress] = look;
  const auto [up, down] = VIEWPORT::STEPS[stand.step];
  const Raster &raster = halved == 0 ? source.full : source.halves[halved - 1];
  const auto axis = [&](Whole full, Whole copy, Whole pixels, Float middle) {
    return Axis{
      Part(full * down), Part((pixels * up) << halved),
      Part(full * pixels * up), corner(middle, stand.step, side), copy};
  };
  return {
    raster, axis(source.full.w, raster.w, made.w, stand.middle.x),
    axis(source.full.h, raster.h, made.h, stand.middle.y)};
}

auto fine(const Copy &copy) -> Flag {
  const auto &[raster, across, down] = copy;
  return across.shown >= across.whole && down.shown >= down.whole;
}

}  // namespace

auto PIXELS::CONVERT::PANE::chosen(
  const Source &source, SIZE::Sides made, const Look &look) -> Copy {
  for (Whole halved = source.halves.size(); halved > 0; --halved)
    if (const Copy copy = ::copied(source, halved, made, look); ::fine(copy))
      return copy;
  return ::copied(source, 0, made, look);
}

auto PIXELS::CONVERT::PANE::covered(
  const Source &source, SIZE::Sides made, const Look &look) -> Covered {
  const Copy copy = chosen(source, made, look);
  return {copy, cover(copy.across, look.side), cover(copy.down, look.side)};
}
