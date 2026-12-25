// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "journal.parts.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::JOURNAL;
using namespace PIXELS::PICTURE;

auto numbered(Pen &pen, const Tile &tile) -> Whole {
  if (!tile) return 0;
  const auto [found, made] = pen.known.try_emplace(tile.get());
  JOURNAL::Known &known = found->second;
  if (!made && !known.tile.expired()) return known.number;
  known = {tile, ++pen.count};
  pen.owed.push_back({known.number, tile});
  return known.number;
}

auto alike(const Tiles &one, const Tiles &other) -> Flag {
  return one.table && one.table == other.table && one.size == other.size;
}

auto based(const Vector<Tiles> &tables, const Tiles &old, const Tiles &tiles)
  -> Whole {
  const auto same = [](const Tiles &wanted) {
    return [&wanted](const Tiles &one) { return ::alike(one, wanted); };
  };
  auto found = std::ranges::find_if(tables, same(tiles));
  if (found == tables.end() && tiles.table && old.size == tiles.size)
    found = std::ranges::find_if(tables, same(old));
  return Whole(found - tables.begin());
}

}  // namespace

auto PIXELS::JOURNAL::PARTS::known(const Picture &before) -> Known {
  Known known;
  for (const Layer &layer : before.layers) known.tables.push_back(layer.tiles);
  known.masks.push_back(before.selection);
  if (!before.piece) return known;
  const Piece &piece = *before.piece;
  known.tables.insert(known.tables.end(), {piece.tiles, piece.hole.tiles});
  known.masks.insert(known.masks.end(), {piece.mask, piece.hole.selection});
  return known;
}

void PIXELS::JOURNAL::PARTS::table(
  Making &making, const Tiles &old, const Tiles &tiles) {
  auto &[pen, out, known] = making;
  const Whole from = ::based(known.tables, old, tiles);
  const Flag bare = from == known.tables.size();
  const Tiles base = bare ? Tiles{tiles.size, nullptr} : known.tables[from];
  BYTES::whole(out, bare ? 0 : from + 1);
  if (bare) BYTES::whole(out, tiles.size.w);
  if (bare) BYTES::whole(out, tiles.size.h);
  Vector<std::pair<Whole, Whole>> patches;
  if (base.table != tiles.table)
    for (Whole tile = 0; tile < PICTURE::tiles(tiles.size); ++tile)
      if (const Tile &laid = at(tiles, tile); laid != at(base, tile))
        patches.emplace_back(tile, ::numbered(pen, laid));
  BYTES::whole(out, patches.size());
  for (Whole least = 0; const auto &[tile, number] : patches) {
    BYTES::whole(out, tile - least);
    BYTES::whole(out, number);
    least = tile + 1;
  }
  known.tables.push_back(tiles);
}
