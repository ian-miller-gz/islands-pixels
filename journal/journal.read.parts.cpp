// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.limits.hpp"
#include "journal.taken.hpp"
#include "journal.tile.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::JOURNAL;
using namespace PIXELS::PICTURE;

auto marked(Whole marks, Whole mark) -> Flag { return (marks & mark) != 0; }

}  // namespace

auto PIXELS::JOURNAL::PARTS::size(BYTES::Body &body) -> Size {
  const Whole w = BYTES::whole(body, 1, MOST);
  return {w, BYTES::whole(body, 1, MOST)};
}

auto PIXELS::JOURNAL::PARTS::name(BYTES::Body &body) -> String {
  const String name = BYTES::text(body, PALETTE::LETTERS * LIMIT::WIDE);
  if (std::ranges::count_if(name, BYTES::lead) > Integer(PALETTE::LETTERS))
    BYTES::refuse(body);
  return name;
}

auto PIXELS::JOURNAL::PARTS::tile(Taking &taking) -> Tile {
  Reading &reading = taking.reading;
  const Whole number = BYTES::whole(taking.body, 0, reading.tiles.size());
  if (number == 0) return nullptr;
  Stored &stored = reading.tiles[number - 1];
  if (Tile held = stored.tile.lock()) return held;
  const Byte *bytes = reading.bytes.data();
  BYTES::Body body{bytes + stored.at, bytes + stored.end};
  Tile made = JOURNAL::tile(body);
  stored.tile = made;
  return made;
}

auto PIXELS::JOURNAL::PARTS::table(Taking &taking) -> Tiles {
  Vector<Tiles> &tables = taking.known.tables;
  BYTES::Body &body = taking.body;
  const Whole from = BYTES::whole(body, 0, tables.size());
  Tiles tiles = from == 0 ? Tiles{size(body), nullptr} : tables[from - 1];
  const Whole most = PICTURE::tiles(tiles.size);
  Vector<Patch> patches;
  Whole place = 0;
  for (Whole left = BYTES::whole(body, 0, most); left > 0 && body.good;
       --left) {
    place += BYTES::whole(body, 0, most);
    if (place >= most) BYTES::refuse(body);
    patches.push_back({place++, tile(taking)});
  }
  if (!body.good) return {};
  if (!patches.empty()) tiles = with(tiles, patches);
  tables.push_back(tiles);
  return tiles;
}

auto PIXELS::JOURNAL::PARTS::mask(Taking &taking) -> Selection {
  Vector<Selection> &masks = taking.known.masks;
  const Whole way = BYTES::whole(taking.body, 0, WRITTEN + masks.size());
  if (way == NOTHING) return nullptr;
  if (way >= KNOWN) return masks[way - KNOWN];
  masks.push_back(JOURNAL::mask(taking.body));
  return masks.back();
}

auto PIXELS::JOURNAL::PARTS::piece(Taking &taking)
  -> std::shared_ptr<const Piece> {
  BYTES::Body &body = taking.body;
  if (BYTES::whole(body, 0, 1) == 0) return nullptr;
  Piece piece;
  piece.layer = BYTES::whole(body, 0, LIMIT::NUMBER);
  piece.x = Integer(BYTES::integer(body, LIMIT::FAR));
  piece.y = Integer(BYTES::integer(body, LIMIT::FAR));
  const Whole marks = BYTES::whole(body, 0, FLIPPED | COVER | CHOSEN | MOVED);
  piece.flipped = ::marked(marks, FLIPPED);
  piece.cover = ::marked(marks, COVER);
  piece.chosen = ::marked(marks, CHOSEN);
  piece.moved = ::marked(marks, MOVED);
  piece.quarters = BYTES::whole(body, 0, LIMIT::QUARTERS);
  piece.scale = BYTES::whole(body, 1, LIMIT::SCALE);
  piece.tiles = table(taking);
  piece.mask = mask(taking);
  piece.hole = {table(taking), mask(taking)};
  return std::make_shared<const Piece>(std::move(piece));
}
