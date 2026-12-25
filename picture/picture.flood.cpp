// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "picture.flood.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using FLOOD::Flood;

void spread(Flood &flood, Whole tile, const Rows &fresh) {
  const Cell at = corner(flood.size, tile);
  const auto halo = FLOOD::halo(fresh, flood.corners);
  for (Whole place = 0; place < halo.size(); ++place) {
    if (halo[place] == Rows{}) continue;
    const Integer x = Integer(place % FLOOD::ABOUT) - 1;
    const Integer y = Integer(place / FLOOD::ABOUT) - 1;
    const Whole near =
      seat(flood.size, {at.x + x * Integer(SIDE), at.y + y * Integer(SIDE)});
    if (near != tile && near != NONE) FLOOD::reach(flood, near, halo[place]);
  }
}

void taken(Flood &flood, const FLOOD::Open &open) {
  const Whole tile = flood.waiting[flood.next++];
  const Rows seeds = flood.owed.extract(tile).mapped();
  Rows held = rows(flood.found, tile), free = open(tile);
  for (Whole y = 0; y < SIDE; ++y) free[y] &= ~held[y];
  const Rows fresh = FLOOD::grown(seeds, free, flood.corners);
  if (fresh == Rows{}) return;
  for (Whole y = 0; y < SIDE; ++y) held[y] |= fresh[y];
  put(flood.found, tile, held);
  ::spread(flood, tile, fresh);
}

}  // namespace

auto PIXELS::PICTURE::FLOOD::create(Size size, Flag corners) -> Flood {
  Flood flood;
  flood.size = flood.found.size = size;
  flood.corners = corners;
  return flood;
}

void PIXELS::PICTURE::FLOOD::reach(Flood &flood, Whole tile, const Rows &rows) {
  const Rows held = PICTURE::rows(flood.found, tile);
  Rows fresh{};
  for (Whole y = 0; y < SIDE; ++y) fresh[y] = rows[y] & ~held[y];
  if (fresh == Rows{}) return;
  const auto [owed, first] = flood.owed.try_emplace(tile, Rows{});
  for (Whole y = 0; y < SIDE; ++y) owed->second[y] |= fresh[y];
  if (first) flood.waiting.push_back(tile);
}

auto PIXELS::PICTURE::FLOOD::turn(Flood &flood, const Open &open, Whole tiles)
  -> Flag {
  for (; tiles > 0 && flood.next < flood.waiting.size(); --tiles)
    ::taken(flood, open);
  if (flood.next < flood.waiting.size()) return false;
  flood.waiting.clear();
  flood.next = 0;
  return true;
}
