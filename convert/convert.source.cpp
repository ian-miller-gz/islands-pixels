// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "convert.reduce.internal.hpp"
#include "convert.turned.hpp"

namespace {
using namespace PIXELS;
using CONVERT::Raster;

constexpr Whole SMALL = 256;

auto longest(const Raster &raster) -> Whole {
  return std::max(raster.w, raster.h);
}

auto parts(Whole side) -> Whole {
  return (side + CONVERT::MOST - 1) / CONVERT::MOST;
}

}  // namespace

auto PIXELS::CONVERT::source(Raster raster, Whole turn) -> Source {
  Source made;
  made.full = turned(std::move(raster), turn);
  made.w = made.full.w;
  made.h = made.full.h;
  if (const Whole by = ::parts(::longest(made.full)); by > 1)
    made.full = REDUCE::merged(made.full, by);
  const Raster *last = &made.full;
  while (::longest(*last) > ::SMALL) {
    Raster half = REDUCE::merged(*last, 2);
    last = &made.halves.emplace_back(std::move(half));
  }
  return made;
}
