// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "convert.pane.internal.hpp"
#include "convert.pane.light.hpp"
#include "convert.reduce.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using namespace PIXELS::CONVERT::PANE;
using PICTURE::Colour;
using REDUCE::Span;

void gather(Line &line, const Colour *row, const Vector<Span> &across) {
  const LIGHT::Level *levels = LIGHT::levels();
  for (Whole at = 0; at < line.size(); ++at) {
    const auto &[from, count, first, middle, last] = across[at];
    Light sum;
    add(sum, light(row[from], levels), Float(first));
    for (Whole one = 1; one + 1 < count; ++one)
      add(sum, light(row[from + one], levels), Float(middle));
    if (count > 1) add(sum, light(row[from + count - 1], levels), Float(last));
    line[at] = sum;
  }
}

auto single(const Cover &cover) -> Flag {
  return std::ranges::all_of(
    cover.spans, [](const Span &span) { return span.count == 1; });
}

auto picked(const Raster &copy, const Cover &across, const Cover &down)
  -> Raster {
  Raster made{across.spans.size(), down.spans.size(), {}};
  made.pixels.resize(made.w * made.h);
  Colour *to = made.pixels.data();
  for (const Span &row : down.spans)
    for (const Span &column : across.spans)
      *to++ = copy.pixels[row.from * copy.w + column.from];
  return made;
}

auto averaged(const Raster &copy, const Cover &across, const Cover &down)
  -> Raster {
  const auto &columns = across.spans;
  Raster made{columns.size(), down.spans.size(), {}};
  made.pixels.resize(made.w * made.h);
  Colour *to = made.pixels.data();
  Line line(made.w), sums(made.w);
  const PALETTE::Channel *channels = LIGHT::channels();
  Whole read = NONE;
  for (const Span &span : down.spans) {
    std::ranges::fill(sums, Light{});
    for (Whole row = span.from; row < span.from + span.count; ++row) {
      if (row != read)
        ::gather(line, copy.pixels.data() + row * copy.w, columns);
      read = row;
      const Float share = Float(REDUCE::share(span, row));
      for (Whole at = 0; at < made.w; ++at) add(sums[at], line[at], share);
    }
    const Float tall = Float(total(span));
    for (Whole at = 0; at < made.w; ++at)
      *to++ = shade(sums[at], Float(total(columns[at])) * tall, channels);
  }
  return made;
}

}  // namespace

auto PIXELS::CONVERT::PANE::mean(
  const Raster &copy, const Cover &across, const Cover &down) -> Raster {
  const Flag plain = ::single(across) && ::single(down);
  return plain ? ::picked(copy, across, down) : ::averaged(copy, across, down);
}
