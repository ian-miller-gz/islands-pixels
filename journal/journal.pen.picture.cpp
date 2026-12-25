// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.parts.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::JOURNAL;
using PICTURE::Layer;
using PICTURE::Picture;

auto held(const String &name) -> String {
  Whole letters = 0, end = 0;
  for (; end < name.size(); ++end)
    if (BYTES::lead(name[end]) && ++letters > PALETTE::LETTERS) break;
  return name.substr(0, end);
}

auto alike(const Layer &one, const Layer &other) -> Flag {
  return one.number == other.number && one.facts == other.facts &&
         one.tiles.size == other.tiles.size &&
         one.tiles.table == other.tiles.table;
}

auto parted(const Picture &before, const Picture &after) -> Whole {
  const auto part = [](PARTS::Part part, Flag differs) {
    return differs ? Whole(part) : 0;
  };
  return part(PARTS::SIZE, before.size != after.size) |
         part(PARTS::CELL, before.cell != after.cell) |
         part(PARTS::NEXT, before.next != after.next) |
         part(
           PARTS::STACK,
           !std::ranges::equal(before.layers, after.layers, ::alike)) |
         part(PARTS::SELECTION, before.selection != after.selection) |
         part(PARTS::PIECE, before.piece != after.piece) |
         part(PARTS::PALETTE, before.palette != after.palette) |
         part(PARTS::MACHINE, before.palette.machine != after.palette.machine);
}

void facts(Bytes &out, const PICTURE::Facts &facts) {
  BYTES::text(out, ::held(facts.name));
  BYTES::whole(
    out, (facts.shown ? PARTS::SHOWN : 0) | (facts.locked ? PARTS::LOCKED : 0));
  BYTES::whole(out, facts.opacity);
  BYTES::whole(out, facts.blend);
}

void palette(Bytes &out, const PALETTE::Palette &palette) {
  BYTES::text(out, ::held(palette.name));
  BYTES::whole(out, palette.swatches.size());
  for (const auto &[red, green, blue, name] : palette.swatches) {
    for (const PALETTE::Channel channel : {red, green, blue})
      BYTES::fixed(out, channel, sizeof(channel));
    BYTES::text(out, ::held(name));
  }
}

void numbers(Bytes &out, const Vector<Whole> &numbers) {
  for (const Whole number : numbers) BYTES::whole(out, number);
}

}  // namespace

void PIXELS::JOURNAL::PARTS::add(
  Making &making, const Picture &before, const Picture &after) {
  Bytes &out = making.out;
  const Whole parts = ::parted(before, after);
  ::numbers(out, {parts, after.aimed});
  if ((parts & SIZE) != 0) ::numbers(out, {after.size.w, after.size.h});
  if ((parts & CELL) != 0)
    ::numbers(out, {after.cell.w, after.cell.h, after.cell.x, after.cell.y});
  if ((parts & NEXT) != 0) ::numbers(out, {after.next});
  if ((parts & STACK) != 0) layers(making, before, after);
  if ((parts & SELECTION) != 0) mask(making, after.selection);
  if ((parts & PIECE) != 0) piece(making, before, after);
  if ((parts & PALETTE) != 0) ::palette(out, after.palette);
  if ((parts & MACHINE) != 0) BYTES::text(out, ::held(after.palette.machine));
}

void PIXELS::JOURNAL::PARTS::layers(
  Making &making, const Picture &before, const Picture &after) {
  Bytes &out = making.out;
  BYTES::whole(out, after.layers.size());
  for (const Layer &layer : after.layers) {
    const Whole old = PICTURE::place(before, layer.number);
    const Layer from = old == NONE ? Layer{} : before.layers[old];
    const Flag stated = layer.facts != from.facts;
    const Flag laid = layer.tiles.size != from.tiles.size ||
                      layer.tiles.table != from.tiles.table;
    ::numbers(
      out, {layer.number, Whole(stated ? FACTS : 0) | Whole(laid ? TILES : 0)});
    if (stated) ::facts(out, layer.facts);
    if (laid) table(making, from.tiles, layer.tiles);
  }
}
