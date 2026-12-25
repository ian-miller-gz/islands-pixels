// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstring>
#include <tuple>
#include <utility>

#include "picture.edit.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto alike(const Tile &one, const Tile &other) -> Flag {
  if (one == other) return true;
  return one && other &&
         std::memcmp(one->data(), other->data(), sizeof(Pixels)) == 0;
}

auto alike(const Tiles &one, const Tiles &other) -> Flag {
  if (one.size != other.size) return false;
  if (one.table == other.table) return true;
  for (Whole tile = 0; tile < tiles(one.size); ++tile)
    if (!::alike(at(one, tile), at(other, tile))) return false;
  return true;
}

auto alike(const Selection &one, const Selection &other) -> Flag {
  return one == other || (one && other && *one == *other);
}

auto alike(const Layer &one, const Layer &other) -> Flag {
  return one.number == other.number && one.facts == other.facts &&
         ::alike(one.tiles, other.tiles);
}

auto placed(const Piece &piece) {
  return std::tuple(
    piece.layer, piece.x, piece.y, piece.flipped, piece.quarters, piece.scale,
    piece.cover, piece.chosen, piece.moved);
}

auto alike(
  const std::shared_ptr<const Piece> &one,
  const std::shared_ptr<const Piece> &other) -> Flag {
  if (one == other) return true;
  return one && other && ::placed(*one) == ::placed(*other) &&
         ::alike(one->tiles, other->tiles) && ::alike(one->mask, other->mask) &&
         ::alike(one->hole.tiles, other->hole.tiles) &&
         ::alike(one->hole.selection, other->hole.selection);
}

auto settled(const Tiles &before, const Tiles &after) -> Tiles {
  if (before.size != after.size || !after.table) return after;
  if (before.table == after.table) return before;
  Vector<Tile> table = *after.table;
  Flag changed = false;
  for (Whole tile = 0; tile < table.size(); ++tile) {
    const Tile &old = at(before, tile);
    if (::alike(old, table[tile]))
      table[tile] = old;
    else
      changed = true;
  }
  if (!changed) return before;
  return {after.size, std::make_shared<const Vector<Tile>>(std::move(table))};
}

}  // namespace

auto PIXELS::PICTURE::edit(Kind kind, const Picture &before, Picture after)
  -> Edit {
  for (Layer &layer : after.layers)
    if (const Whole old = place(before, layer.number); old != NONE)
      layer.tiles = ::settled(before.layers[old].tiles, layer.tiles);
  if (after.selection && after.selection->tiles.empty())
    after.selection = nullptr;
  if (::alike(before.selection, after.selection))
    after.selection = before.selection;
  if (::alike(before.piece, after.piece)) after.piece = before.piece;
  return {kind, before, std::move(after)};
}

auto PIXELS::PICTURE::none(const Edit &edit) -> Flag {
  const Picture &before = edit.before, &after = edit.after;
  return before.size == after.size && before.cell == after.cell &&
         std::ranges::equal(
           before.layers, after.layers,
           [](const Layer &one, const Layer &other) {
             return ::alike(one, other);
           }) &&
         ::alike(before.selection, after.selection) &&
         ::alike(before.piece, after.piece) && before.palette == after.palette;
}
