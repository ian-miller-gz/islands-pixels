// SPDX-License-Identifier: AGPL-3.0-or-later
#include <limits>
#include <utility>

#include "convert.reduce.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using namespace PIXELS::CONVERT::REDUCE;

constexpr void (*STEPS[])(Work &) = {averaged, detailed, picked};

auto passed(Whole w, Vector<Span> down) -> Pass {
  const Whole read = down.empty() ? 0 : down.front().from, h = down.size();
  return {
    .down = std::move(down), .read = read, .sums = {}, .raster = {w, h, {}}};
}

auto parted(const Vector<Span> &spans, const Rows &rows) -> Vector<Span> {
  const auto from = spans.begin() + std::ptrdiff_t(rows.from);
  return {from, from + std::ptrdiff_t(rows.count)};
}

auto wider(const Rows &rows, Whole h) -> Rows {
  const Whole from = rows.from == 0 ? 0 : rows.from - 1;
  return held({from, rows.from + rows.count + 1 - from}, h);
}

}  // namespace

auto PIXELS::CONVERT::REDUCE::begin(
  Held source, const Choice &choice, const Rows &rows) -> Work {
  Work work;
  work.choice = choice;
  work.choice.sides = SIZE::held({source->w, source->h}, choice.sides);
  const auto [w, h] = work.choice.sides;
  const Rows made = CONVERT::held(rows, h);
  const Vector<Span> down = shares(source->h, h);
  work.from = made.from;
  work.across = shares(source->w, w);
  if (choice.way == DETAIL)
    work.mean = ::passed(w, ::parted(down, ::wider(made, h)));
  work.made = ::passed(w, ::parted(down, made));
  work.source = std::move(source);
  return work;
}

auto PIXELS::CONVERT::REDUCE::finished(const Pass &pass) -> Flag {
  return pass.made == pass.down.size();
}

auto PIXELS::CONVERT::REDUCE::turn(Work &work, Whole rows) -> Flag {
  for (; rows > 0 && !finished(work.made); --rows)
    ::STEPS[work.choice.way](work);
  return finished(work.made);
}

auto PIXELS::CONVERT::REDUCE::done(Work &work) -> Raster {
  return std::move(work.made.raster);
}

auto PIXELS::CONVERT::REDUCE::merged(const Raster &raster, Whole by) -> Raster {
  Work work;
  work.source = Held(Held{}, &raster);
  work.choice.soft = true;
  work.across = blocks(raster.w, by);
  work.made = ::passed(work.across.size(), blocks(raster.h, by));
  static_cast<void>(turn(work, std::numeric_limits<Whole>::max()));
  return done(work);
}
