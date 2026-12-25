// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.taken.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto over(const Selection &selection, Size size) -> Flag {
  return !selection || selection->size == size;
}

auto lies(const Piece &piece, Size size) -> Flag {
  return piece.mask && piece.mask->size == piece.tiles.size &&
         piece.hole.tiles.size == size && ::over(piece.hole.selection, size);
}

}  // namespace

auto PIXELS::JOURNAL::PARTS::agreed(const Picture &picture) -> Flag {
  const auto stands = [&picture](const Layer &layer) {
    return layer.number < picture.next && layer.tiles.size == picture.size;
  };
  return !picture.layers.empty() &&
         std::ranges::all_of(picture.layers, stands) &&
         ::over(picture.selection, picture.size) &&
         (!picture.piece || ::lies(*picture.piece, picture.size));
}
