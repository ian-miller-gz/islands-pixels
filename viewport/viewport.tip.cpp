// SPDX-License-Identifier: AGPL-3.0-or-later
#include "viewport.tip.hpp"

#include <cmath>
#include <limits>

#include "viewport.tip.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWPORT::TIP;

constexpr Float OPEN = std::numeric_limits<Float>::infinity();

void capped(Edge &edge, const Band &first, const Band &last) {
  const auto &[west, east, north, below] = first;
  add(edge.light, west, north, east - west, 1.0f);
  add(edge.dark, west - 1.0f, north - 1.0f, east - west + 2.0f, 1.0f);
  const auto &[left, right, above, south] = last;
  add(edge.light, left, south - 1.0f, right - left, 1.0f);
  add(edge.dark, left - 1.0f, south, right - left + 2.0f, 1.0f);
}

auto traced(const Vector<Band> &bands, Float wide) -> Edge {
  Edge edge;
  for (Whole at = 0; at < bands.size(); ++at) {
    const auto &[west, east, north, south] = bands[at];
    const Band *above = at == 0 ? nullptr : &bands[at - 1];
    const Band *below = at + 1 == bands.size() ? nullptr : &bands[at + 1];
    trace(
      edge,
      {west, above ? above->west : ::OPEN, below ? below->west : ::OPEN, north,
       south},
      0.0f);
    trace(
      edge,
      {wide - east, above ? wide - above->east : ::OPEN,
       below ? wide - below->east : ::OPEN, north, south},
      wide);
  }
  ::capped(edge, bands.front(), bands.back());
  return edge;
}

auto crossed(Float wide) -> Edge {
  const Float middle = std::floor(wide / 2.0f);
  Edge edge;
  for (const Float at : {-GAP - ARM, wide + GAP}) {
    add(edge.light, at, middle, ARM, 1.0f);
    add(edge.dark, at, middle + 1.0f, ARM, 1.0f);
    add(edge.light, middle, at, 1.0f, ARM);
    add(edge.dark, middle + 1.0f, at, 1.0f, ARM);
  }
  return edge;
}

}  // namespace

auto PIXELS::VIEWPORT::TIP::edge(const PICTURE::Tip &tip, Float scale) -> Edge {
  const Float wide = std::round(Float(tip.size) * scale);
  if (wide < NARROW) return ::crossed(wide);
  return ::traced(bands(tip, scale), wide);
}
