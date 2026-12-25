// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "convert.stages.internal.hpp"

auto PIXELS::CONVERT::STAGES::read(Work &work, const Raster &raster) -> Flag {
  const Whole left = std::min(rows(raster.w), raster.h - work.row);
  COLOURS::add(
    work.colours, raster.pixels.data() + work.row * raster.w, left * raster.w);
  work.row += left;
  return work.row == raster.h;
}

auto PIXELS::CONVERT::STAGES::counted(Work &work) -> Flag {
  const auto &[ask, small, count, palette] = work.kept;
  if (work.ask.wear != COUNT || count == work.ask.count) return true;
  if (!read(work, *small)) return false;
  work.palette = QUANTIZE::make(work.colours, work.ask.count);
  work.colours = {};
  return true;
}

auto PIXELS::CONVERT::STAGES::chosen(Work &work) -> Flag {
  if (work.ask.wear != COUNT || work.kept.count == work.ask.count) return true;
  if (!QUANTIZE::turn(work.palette, work.share)) return false;
  work.kept.palette = QUANTIZE::done(work.palette);
  work.kept.count = work.ask.count;
  work.palette = {};
  return true;
}

auto PIXELS::CONVERT::STAGES::told(Work &work) -> Flag {
  Source &made = work.result.made;
  if (!read(work, made.full)) return false;
  work.result.worn = COLOURS::count(work.colours);
  made = source(std::move(made.full), 1);
  return true;
}
