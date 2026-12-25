// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <tuple>

#include "convert.quantize.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using namespace PIXELS::CONVERT::QUANTIZE;
using PALETTE::Colour;
namespace LIGHT = PALETTE::LIGHT;
namespace OKLAB = PALETTE::OKLAB;

constexpr Flag (*STAGES[])(Making &, const Share &) = {
  split, settled, served, settled};

auto kept(Making &making) {
  for (const Point &point : making.points) making.centres.push_back(point.lab);
  making.worn.assign(making.points.size(), true);
  making.stage = std::size(::STAGES);
}

auto pointed(const Vector<COLOURS::Worn> &worn) -> Vector<Point> {
  Vector<Point> points;
  for (Whole from = 0; from < worn.size(); from += OKLAB::LANES) {
    const Whole some = std::min(OKLAB::LANES, worn.size() - from);
    OKLAB::Lights lights;
    for (Whole lane = 0; lane < some; ++lane) {
      lights.red[lane] = worn[from + lane].light.red;
      lights.green[lane] = worn[from + lane].light.green;
      lights.blue[lane] = worn[from + lane].light.blue;
    }
    const OKLAB::Labs labs = OKLAB::labs(lights);
    for (Whole lane = 0; lane < some; ++lane)
      points.push_back(
        {{labs.l[lane], labs.a[lane], labs.b[lane]},
         Exact(worn[from + lane].count)});
  }
  return points;
}

auto placed(Colour colour) {
  return std::tuple(
    OKLAB::lab(LIGHT::light(colour)).l, colour.red, colour.green, colour.blue);
}

}  // namespace

auto PIXELS::CONVERT::QUANTIZE::make(
  const COLOURS::Colours &colours, Whole count) -> Making {
  Making making;
  making.count = std::clamp(count, LEAST, MOST);
  making.points = ::pointed(COLOURS::listed(colours));
  if (making.points.size() <= making.count)
    ::kept(making);
  else
    box(making);
  return making;
}

auto PIXELS::CONVERT::QUANTIZE::turn(Making &making, const Share &share)
  -> Flag {
  if (
    making.stage < std::size(::STAGES) && ::STAGES[making.stage](making, share))
    ++making.stage;
  return making.stage == std::size(::STAGES);
}

auto PIXELS::CONVERT::QUANTIZE::done(const Making &making) -> PALETTE::Palette {
  Vector<Colour> colours;
  for (Whole at = 0; at < making.centres.size(); ++at)
    if (making.worn[at])
      colours.push_back(
        LIGHT::colour(OKLAB::light(making.centres[at]), PALETTE::WHOLE));
  std::ranges::sort(colours, {}, ::placed);
  const auto twins = std::ranges::unique(colours);
  colours.erase(twins.begin(), twins.end());
  PALETTE::Palette palette;
  for (const Colour colour : colours)
    palette.swatches.push_back(PALETTE::swatch(colour));
  return palette;
}
