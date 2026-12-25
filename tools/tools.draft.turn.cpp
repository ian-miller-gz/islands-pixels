// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "tools.draft.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using TOOLS::DRAFT::Draft;

auto taken(Draft &draft, Whole tiles, const Window &view) -> Vector<Whole> {
  Vector<Flag> seen(draft.awaited.size());
  for (const Whole tile : met(draft.before.size, view)) seen[tile] = true;
  Vector<Whole> &stale = draft.stale;
  std::ranges::stable_partition(stale, [&](Whole tile) { return seen[tile]; });
  const auto end = stale.begin() + Integer(std::min(tiles, stale.size()));
  Vector<Whole> taken(stale.begin(), end);
  stale.erase(stale.begin(), end);
  for (const Whole tile : taken) draft.awaited[tile] = false;
  return taken;
}

auto made(const Draft &draft, const Tiles &tiles, Whole tile) -> Tile {
  const Rows wanted = rows(draft.mask, tile);
  const Tile &under = at(tiles, tile);
  if (wanted == Rows{}) return under;
  const Tile laid =
    draft.ink.ramp.colours.empty()
      ? draft.laid
      : TOOLS::GRADIENT::tile(draft.ink.ramp, corner(draft.before.size, tile));
  if (draft.solid && wanted == FULL) return laid;
  return lay(under, wanted, laid, draft.ink.erase);
}

}  // namespace

auto PIXELS::TOOLS::DRAFT::turn(Draft &draft, Whole tiles, const Window &view)
  -> Vector<Whole> {
  const Tiles &under = layer(draft.before, draft.before.aimed).tiles;
  Tiles &drawn =
    draft.drawn.layers[place(draft.drawn, draft.drawn.aimed)].tiles;
  Vector<Patch> patches;
  Vector<Whole> changed;
  for (const Whole tile : ::taken(draft, tiles, view)) {
    Tile laid = ::made(draft, under, tile);
    if (laid == at(drawn, tile)) continue;
    patches.push_back({tile, std::move(laid)});
    changed.push_back(tile);
  }
  if (!patches.empty()) drawn = with(drawn, patches);
  return changed;
}
