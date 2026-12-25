// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "convert.reduce.gather.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using PICTURE::Colour;
using REDUCE::Work;

constexpr Whole REACH = 3;

auto beside(Whole at, Whole step, Whole most) -> Whole {
  return std::min(std::max<Whole>(at + step, 1) - 1, most - 1);
}

auto smoothed(const Raster &mean, Whole x, Whole y) -> Colour {
  Whole red = 0, green = 0, blue = 0, all = 0;
  for (Whole place = 0; place < REACH * REACH; ++place) {
    const Whole down = place / REACH, across = place % REACH;
    const Colour &one =
      mean.pixels
        [::beside(y, down, mean.h) * mean.w + ::beside(x, across, mean.w)];
    const Whole heft = (1 + down % 2) * (1 + across % 2) * one.alpha;
    red += heft * one.red;
    green += heft * one.green;
    blue += heft * one.blue;
    all += heft;
  }
  if (all == 0) return {};
  const auto part = [all](Whole sum) {
    return PICTURE::Channel((sum + all / 2) / all);
  };
  return {part(red), part(green), part(blue), PALETTE::WHOLE};
}

auto above(const Work &work) -> Whole { return work.from == 0 ? 0 : 1; }

void smooth(Work &work, Whole row) {
  work.shades.clear();
  for (Whole at = 0; at < work.across.size(); ++at)
    work.shades.push_back(
      ::smoothed(work.mean.raster, at, ::above(work) + row));
}

void laid(Work &work, Whole row, Whole share) {
  if (work.made.read == work.made.down[row].from) ::smooth(work, row);
  REDUCE::gather(
    work.made, work, share,
    [&, levels = LIGHT::levels(), weights = REDUCE::weights()](
      Whole at, const Colour *pixels, Whole count) {
      return REDUCE::summed(
        pixels, count, levels,
        [weights, shade = work.shades[at]](const Colour &pixel) {
          return std::uint64_t{pixel.alpha} *
                 weights[REDUCE::apart(pixel, shade)];
        });
    });
}

void closed(Work &work, Whole row) {
  const Vector<REDUCE::Sum> &sums = work.made.sums;
  const Whole first = (::above(work) + row) * sums.size();
  for (Whole at = 0; at < sums.size(); ++at) {
    const Colour &even = work.mean.raster.pixels[first + at];
    const Flag plain = even.alpha == 0 || sums[at].heft == 0;
    work.made.raster.pixels.push_back(
      REDUCE::edged(
        plain ? even : REDUCE::mean(sums[at], even.alpha), work.choice.soft));
  }
}

}  // namespace

void PIXELS::CONVERT::REDUCE::detailed(Work &work) {
  if (!finished(work.mean)) return average(work, work.mean, true);
  read(
    work, work.made, [&](Whole row, Whole share) { ::laid(work, row, share); },
    [&](Whole row) { ::closed(work, row); });
}
