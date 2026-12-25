// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.select.hpp"

namespace {
using namespace PIXELS;
constexpr Whole EIGHT = 8;
}  // namespace

auto PIXELS::TOOLS::SELECT::packed(const PICTURE::Mask &mask, Whole tile)
  -> Packed {
  Packed packed{};
  const auto found = mask.tiles.find(tile);
  if (found == mask.tiles.end()) return packed;
  for (Whole y = 0; y < PICTURE::SIDE; ++y)
    for (Whole at = 0; at < BYTES; ++at)
      packed[y * BYTES + at] = Byte(found->second[y] >> at * ::EIGHT);
  return packed;
}

auto PIXELS::TOOLS::SELECT::changed(
  const PICTURE::Mask &before, const PICTURE::Mask &after) -> Vector<Whole> {
  Vector<Whole> tiles;
  for (const auto &[tile, rows] : after.tiles) {
    const auto found = before.tiles.find(tile);
    if (found == before.tiles.end() || found->second != rows)
      tiles.push_back(tile);
  }
  for (const auto &[tile, rows] : before.tiles)
    if (!after.tiles.contains(tile)) tiles.push_back(tile);
  std::ranges::sort(tiles);
  return tiles;
}
