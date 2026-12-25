// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "convert.pane.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using namespace PIXELS::CONVERT::PANE;

struct Stay {
  Whole to = 0, from = 0;
  Whole count = 0;
};

struct Run {
  Integer begin = 0, end = 0;
};

auto run(const Axis &axis, const Cover &cover) -> Run {
  const Integer begin = Integer(cover.from) - axis.corner;
  return {begin, begin + Integer(cover.spans.size())};
}

auto stay(const Run &now, const Run &last) -> Stay {
  const Integer begin = std::max(now.begin, last.begin);
  const Integer end = std::min(now.end, last.end);
  if (end <= begin) return {};
  return {
    Whole(begin - now.begin), Whole(begin - last.begin), Whole(end - begin)};
}

auto part(const Cover &cover, Whole from, Whole count) -> Cover {
  const auto begin = cover.spans.begin() + from;
  return {cover.from + from, {begin, begin + count}};
}

struct Block {
  PICTURE::Size size;
  Whole x = 0, y = 0;
  Whole across = 0, down = 0;
};

void lay(Raster &to, const Raster &from, const Block &block) {
  const auto &[size, x, y, across, down] = block;
  for (Whole row = 0; row < size.h; ++row)
    std::copy_n(
      from.pixels.data() + (down + row) * from.w + across, size.w,
      to.pixels.data() + (y + row) * to.w + x);
}

void draw(Raster &made, const Covered &now, const Block &block) {
  const auto &[size, x, y, across, down] = block;
  if (size.w * size.h == 0) return;
  const Raster strip = mean(
    now.copy.raster, ::part(now.across, x, size.w),
    ::part(now.down, y, size.h));
  ::lay(made, strip, block);
}

}  // namespace

auto PIXELS::CONVERT::PANE::moved(
  const Covered &now, const Covered &last, const Raster &image) -> Raster {
  const Stay x = ::stay(
    ::run(now.copy.across, now.across), ::run(last.copy.across, last.across));
  const Stay y =
    ::stay(::run(now.copy.down, now.down), ::run(last.copy.down, last.down));
  const Whole w = now.across.spans.size(), h = now.down.spans.size();
  const Whole east = x.to + x.count, south = y.to + y.count;
  Raster made{w, h, Vector<PICTURE::Colour>(w * h)};
  ::draw(made, now, {{w, y.to}, 0, 0});
  ::draw(made, now, {{x.to, y.count}, 0, y.to});
  ::draw(made, now, {{w - east, y.count}, east, y.to});
  ::draw(made, now, {{w, h - south}, 0, south});
  ::lay(made, image, {{x.count, y.count}, x.to, y.to, x.from, y.from});
  return made;
}
