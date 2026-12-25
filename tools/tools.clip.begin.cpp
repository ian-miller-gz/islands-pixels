// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "tools.clip.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using TOOLS::CLIP::Work;

auto all(Size size) -> Mask { return rest({size, {}}); }

auto masked(Picture picture, Mask chosen, Cell at) -> Work {
  const auto [from, to] = box(chosen);
  Work work{.picture = std::move(picture), .chosen = std::move(chosen)};
  work.from = from;
  work.clip.from = {at.x + from.x, at.y + from.y};
  work.clip.size =
    work.mask.size = {Whole(to.x - from.x), Whole(to.y - from.y)};
  return work;
}

auto flattened(Picture picture, Mask chosen, Cell at) -> Work {
  Work work = ::masked(std::move(picture), std::move(chosen), at);
  work.stacked = met(work.picture.size, box(work.chosen));
  return work;
}

auto shown(const Picture &picture) -> Work {
  const Size size = picture.size;
  Mask chosen = picture.piece       ? PIECE::mask(*picture.piece, size)
                : picture.selection ? *picture.selection
                                    : ::all(size);
  return ::flattened(picture, std::move(chosen), {});
}

auto loose(const Piece &piece) -> Work {
  const Selection shape = PIECE::shape(piece);
  if (shape == piece.mask) {
    Work work;
    work.clip = {
      piece.tiles, piece.mask, PIECE::corner(piece), piece.mask->size};
    return work;
  }
  Picture alone = create(shape->size);
  Piece lying = PIECE::cornered(piece);
  lying.layer = alone.aimed;
  alone.piece = std::make_shared<const Piece>(std::move(lying));
  return ::flattened(std::move(alone), *shape, PIECE::corner(piece));
}

}  // namespace

auto PIXELS::TOOLS::CLIP::begin(const Picture &picture, Flag shown) -> Work {
  if (shown) return ::shown(picture);
  if (picture.piece) return ::loose(*picture.piece);
  const Layer &aimed = layer(picture, picture.aimed);
  if (!picture.selection) return {.clip = taken(aimed)};
  Work work = ::masked(picture, *picture.selection, {});
  work.source = aimed.tiles;
  return work;
}
