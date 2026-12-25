// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "convert.stages.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;

constexpr Whole QUARTER = 4;
constexpr Whole READ = 1U << 18U, MATCHED = 1U << 12U;

auto taken(
  const std::shared_ptr<const Source> &source, const REDUCE::Choice &to)
  -> Held {
  const Raster &full = source->full;
  const Flag small = !source->halves.empty() && to.way != REDUCE::NEAREST &&
                     to.sides.w * ::QUARTER < full.w &&
                     to.sides.h * ::QUARTER < full.h;
  return {source, small ? &source->halves.front() : &full};
}

template <typename Band>
auto joined(Vector<Band> &bands) -> Raster {
  Raster made = done(bands.front());
  for (Whole at = 1; at < bands.size(); ++at) {
    const Raster next = done(bands[at]);
    made.h += next.h;
    made.pixels.insert(
      made.pixels.end(), next.pixels.begin(), next.pixels.end());
  }
  bands.clear();
  return made;
}

}  // namespace

auto PIXELS::CONVERT::STAGES::sized(Work &work) -> Flag {
  if (work.kept.small) return true;
  const REDUCE::Choice &size = work.ask.size;
  const Held taken = ::taken(work.source, size);
  if (work.sizes.empty())
    for (const Rows &band : CONVERT::bands(
           SIZE::held({taken->w, taken->h}, size.sides).h,
           parts(taken->w * taken->h, ::READ)))
      work.sizes.push_back(REDUCE::begin(taken, size, band));
  const Whole slice = rows(taken->w);
  const Flag made = work.share(work.sizes.size(), [&](Whole part) {
    return REDUCE::turn(work.sizes[part], slice);
  });
  if (made)
    work.kept.small = std::make_shared<const Raster>(::joined(work.sizes));
  return made;
}

auto PIXELS::CONVERT::STAGES::given(Work &work) -> Flag {
  const auto &[ask, small, count, palette] = work.kept;
  const QUANTIZE::Choice &dither = work.ask.dither;
  work.result.palette = work.ask.wear == COUNT ? palette : work.ask.palette;
  if (work.ask.wear == ALL) return true;
  const Flag whole = dither.dither == QUANTIZE::DIFFUSION;
  const Whole some = whole ? 1 : parts(small->w * small->h, ::MATCHED);
  for (const Rows &band : CONVERT::bands(small->h, some))
    work.matchings.push_back(
      QUANTIZE::match(small, work.result.palette, dither, band));
  return true;
}

auto PIXELS::CONVERT::STAGES::matched(Work &work) -> Flag {
  const Flag all = work.ask.wear == ALL;
  const Flag made = all || work.share(work.matchings.size(), [&](Whole part) {
    return QUANTIZE::turn(work.matchings[part], 1);
  });
  if (!made) return false;
  work.result.made.full = all ? *work.kept.small : ::joined(work.matchings);
  return true;
}
