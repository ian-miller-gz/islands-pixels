// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.parts.hpp"
#include "journal.tile.hpp"

using namespace PIXELS::PICTURE;

void PIXELS::JOURNAL::PARTS::mask(Making &making, const Selection &mask) {
  Vector<Selection> &masks = making.known.masks;
  if (!mask) return BYTES::whole(making.out, NOTHING);
  const auto found = std::ranges::find(masks, mask);
  if (found != masks.end())
    return BYTES::whole(making.out, KNOWN + Whole(found - masks.begin()));
  BYTES::whole(making.out, WRITTEN);
  JOURNAL::mask(making.out, *mask);
  masks.push_back(mask);
}

void PIXELS::JOURNAL::PARTS::piece(
  Making &making, const Picture &before, const Picture &after) {
  static const Piece none;
  Bytes &out = making.out;
  BYTES::whole(out, Whole(after.piece != nullptr));
  if (!after.piece) return;
  const Piece &piece = *after.piece, &old = before.piece ? *before.piece : none;
  BYTES::whole(out, piece.layer);
  BYTES::integer(out, piece.x);
  BYTES::integer(out, piece.y);
  BYTES::whole(
    out, (piece.flipped ? FLIPPED : 0) | (piece.cover ? COVER : 0) |
           (piece.chosen ? CHOSEN : 0) | (piece.moved ? MOVED : 0));
  BYTES::whole(out, piece.quarters);
  BYTES::whole(out, piece.scale);
  table(making, old.tiles, piece.tiles);
  mask(making, piece.mask);
  table(making, old.hole.tiles, piece.hole.tiles);
  mask(making, piece.hole.selection);
}
