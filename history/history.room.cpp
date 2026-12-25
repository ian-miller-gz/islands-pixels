// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <unordered_set>

#include "history.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using Held = std::unordered_set<const void *>;

struct Parts {
  Vector<const Tiles *> tables;
  Vector<const Mask *> masks;
};

auto parts(const Picture &picture) -> Parts {
  Parts parts;
  for (const Layer &layer : picture.layers)
    parts.tables.push_back(&layer.tiles);
  parts.masks.push_back(picture.selection.get());
  if (!picture.piece) return parts;
  const Piece &piece = *picture.piece;
  parts.tables.insert(parts.tables.end(), {&piece.tiles, &piece.hole.tiles});
  parts.masks.insert(
    parts.masks.end(), {piece.mask.get(), piece.hole.selection.get()});
  return parts;
}

auto fresh(
  const Vector<const Tiles *> &tables, const Vector<const Tiles *> &before,
  Held &known, Whole &bytes) -> Held {
  static const Tiles none;
  Held tiles;
  for (Whole place = 0; place < tables.size(); ++place) {
    const auto &table = tables[place]->table;
    if (!table || !known.insert(table.get()).second) continue;
    const Tiles &old = place < before.size() ? *before[place] : none;
    bytes += table->size() * sizeof(Tile);
    for (Whole n = 0; n < table->size(); ++n) {
      const Tile &tile = (*table)[n];
      if (!tile || tile == at(old, n)) continue;
      if (tile.use_count() == 1)
        bytes += sizeof(Pixels);
      else
        tiles.insert(tile.get());
    }
  }
  return tiles;
}

void lessened(Held &tiles, const Vector<const Tiles *> &tables) {
  for (const Tiles *held : tables) {
    if (!held->table) continue;
    if (tiles.empty()) return;
    for (const Tile &tile : *held->table) tiles.erase(tile.get());
  }
}

auto value(const Picture &picture) -> Whole {
  return sizeof(Picture) + picture.layers.size() * sizeof(Layer) +
         picture.palette.swatches.size() * sizeof(PALETTE::Swatch);
}

}  // namespace

auto PIXELS::HISTORY::weight(const Edit &edit) -> Whole {
  const Parts before = ::parts(edit.before), after = ::parts(edit.after);
  Whole bytes = ::value(edit.before) + ::value(edit.after);
  Held known(before.masks.begin(), before.masks.end());
  for (const Tiles *held : before.tables) known.insert(held->table.get());
  for (const Mask *mask : after.masks)
    if (mask != nullptr && known.insert(mask).second)
      bytes += mask->tiles.size() * sizeof(Rows);
  Held tiles = ::fresh(after.tables, before.tables, known, bytes);
  ::lessened(tiles, before.tables);
  return bytes + tiles.size() * sizeof(Pixels);
}
