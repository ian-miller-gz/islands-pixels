// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "tools.move.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using TOOLS::MOVE::Work;

auto lying(const Window &box) -> Piece {
  const auto &[from, to] = box;
  const Size size{Whole(to.x - from.x), Whole(to.y - from.y)};
  auto mask = std::make_shared<const Mask>(Mask{size, {}});
  return {
    .tiles = {size, nullptr},
    .mask = std::move(mask),
    .x = from.x + to.x,
    .y = from.y + to.y};
}

auto loose(const Picture &before, Picture after, Piece piece) -> Picture {
  piece.layer = before.aimed;
  piece.moved = true;
  piece.hole = {layer(before, before.aimed).tiles, before.selection};
  after.selection = nullptr;
  after.piece = std::make_shared<const Piece>(std::move(piece));
  return after;
}

auto emptied(const Picture &picture) -> Picture {
  if (picture.selection) return TOOLS::CLIP::cleared(picture).after;
  Picture after = picture;
  after.layers[place(after, after.aimed)].tiles = {picture.size, nullptr};
  return after;
}

auto taken(Work &work) -> Picture {
  const Picture &before = work.before;
  const auto clip = TOOLS::CLIP::done(work.taking);
  Piece piece = TOOLS::CLIP::piece(clip, clip.from);
  piece.cover = work.lift.cover;
  piece.chosen = before.selection != nullptr;
  Picture after = work.lift.copy ? before : ::emptied(before);
  return ::loose(before, std::move(after), std::move(piece));
}

auto doubled(Work &work) -> Picture {
  const Picture landed = PIECE::done(work.landing).after;
  return ::loose(landed, landed, *work.before.piece);
}

}  // namespace

auto PIXELS::TOOLS::MOVE::first(const Picture &picture) -> Piece {
  if (picture.piece) return *picture.piece;
  return ::lying(
    picture.selection ? box(*picture.selection) : window(picture.size));
}

auto PIXELS::TOOLS::MOVE::outline(const Picture &picture) -> Piece {
  const Window held = box(*picture.selection);
  Piece piece = ::lying(held);
  piece.mask = std::make_shared<const Mask>(
    shifted(*picture.selection, -held.from.x, -held.from.y, piece.mask->size));
  return piece;
}

auto PIXELS::TOOLS::MOVE::begin(const Picture &picture, const Lift &lift)
  -> Work {
  Work work{.before = picture, .lift = lift};
  if (picture.piece)
    work.landing = PIECE::begin(picture);
  else
    work.taking = CLIP::begin(picture, false);
  return work;
}

auto PIXELS::TOOLS::MOVE::cost(const Work &work) -> Whole {
  if (work.before.piece) return work.landing.reached.size();
  return work.before.selection ? work.before.selection->tiles.size() : 0;
}

auto PIXELS::TOOLS::MOVE::turn(Work &work, Whole tiles) -> Flag {
  const Flag piece = work.before.piece != nullptr;
  if (piece && !PIECE::turn(work.landing, tiles)) return false;
  if (!piece && !CLIP::turn(work.taking, tiles)) return false;
  work.edit =
    edit(PIECED, work.before, piece ? ::doubled(work) : ::taken(work));
  return true;
}

auto PIXELS::TOOLS::MOVE::done(Work &work) -> Edit {
  return std::move(work.edit);
}
