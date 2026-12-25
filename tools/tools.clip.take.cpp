// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <utility>

#include "../composite.hpp"
#include "tools.clip.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using TOOLS::CLIP::Work;

auto held(const Tile &tile, const Rows &rows) -> Flag {
  const Rows whole = drawn(tile);
  for (Whole y = 0; y < SIDE; ++y)
    if ((whole[y] & ~rows[y]) != 0) return false;
  return true;
}

auto gridded(Cell from) -> Flag {
  return Whole(from.x) % SIDE == 0 && Whole(from.y) % SIDE == 0;
}

auto made(Work &work, Whole tile) -> Flag {
  const Whole wide = across(work.clip.size);
  const Rows rows = regathered(work.chosen, work.from, wide, tile);
  if (rows == Rows{}) return false;
  put(work.mask, tile, rows);
  const Tile whole = regathered(work.source, work.from, wide, tile);
  if (!whole) return false;
  const Flag shared = rows == PICTURE::FULL || ::held(whole, rows);
  work.patches.push_back(
    {tile, shared ? whole : lay(nullptr, rows, whole, false)});
  return !shared || !::gridded(work.from);
}

auto stacked(Work &work, Whole &tiles) -> Flag {
  if (work.stacked.empty()) return true;
  for (; tiles > 0 && !work.stacked.empty(); --tiles) {
    const Whole tile = work.stacked.back();
    work.stacked.pop_back();
    work.laid.push_back({tile, COMPOSITE::tile(work.picture, tile)});
  }
  if (!work.stacked.empty()) return false;
  work.source =
    with({work.picture.size, nullptr}, std::exchange(work.laid, {}));
  return true;
}

}  // namespace

auto PIXELS::TOOLS::CLIP::turn(Work &work, Whole tiles) -> Flag {
  if (work.clip.mask) return true;
  if (!::stacked(work, tiles)) return false;
  const Whole all = PICTURE::tiles(work.clip.size);
  for (; tiles > 0 && work.next < all; ++work.next)
    if (::made(work, work.next)) --tiles;
  return work.next == all;
}

auto PIXELS::TOOLS::CLIP::done(Work &work) -> Clip {
  if (work.clip.mask) return std::move(work.clip);
  work.clip.tiles = with({work.clip.size, nullptr}, work.patches);
  work.clip.mask = std::make_shared<const Mask>(std::move(work.mask));
  return std::move(work.clip);
}
