// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "viewport.tip.internal.hpp"

namespace {
using PIXELS::VIEWPORT::TIP::Band;

auto alike(const Band &one, const Band &other) -> Flag {
  return one.west == other.west && one.east == other.east;
}

}  // namespace

auto PIXELS::VIEWPORT::TIP::bands(const PICTURE::Tip &tip, Float scale)
  -> Vector<Band> {
  const auto rounded = [scale](Integer at) {
    return std::round(Float(at) * scale);
  };
  Vector<Band> bands;
  for (const auto &[from, wide] : PICTURE::runs(tip)) {
    const Band band{
      rounded(from.x), rounded(from.x + Integer(wide)), rounded(from.y),
      rounded(from.y + 1)};
    if (band.north == band.south) continue;
    if (!bands.empty() && ::alike(bands.back(), band))
      bands.back().south = band.south;
    else
      bands.push_back(band);
  }
  return bands;
}

void PIXELS::VIEWPORT::TIP::add(
  Vector<Window> &line, Float x, Float y, Float w, Float h) {
  if (w > 0.0f && h > 0.0f) line.push_back({{x, y}, {x + w, y + h}});
}

void PIXELS::VIEWPORT::TIP::trace(Edge &edge, const Side &side, Float mirror) {
  const auto &[at, above, below, north, south] = side;
  const auto laid =
    [mirror](Vector<Window> &line, Float x, Float y, Float w, Float h) {
      add(line, mirror == 0.0f ? x : mirror - x - w, y, w, h);
    };
  const Float in = above > at ? 1.0f : 0.0f, out = below > at ? 1.0f : 0.0f;
  laid(edge.light, at, north + in, 1.0f, south - north - in - out);
  laid(edge.dark, at - 1.0f, north, 1.0f, south - north);
  if (in > 0.0f && std::isfinite(above)) {
    laid(edge.light, at, north, above + 1.0f - at, 1.0f);
    laid(edge.dark, at - 1.0f, north - 1.0f, above - at, 1.0f);
  }
  if (out > 0.0f && std::isfinite(below)) {
    laid(edge.light, at, south - 1.0f, below + 1.0f - at, 1.0f);
    laid(edge.dark, at - 1.0f, south, below - at, 1.0f);
  }
}
