// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "picture.frame.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::PICTURE;

void made(FRAME::Work &work, const Tiles &old) {
  const Size size = work.after.size;
  Tile tile =
    regathered(old, {work.frame.x, work.frame.y}, across(size), work.next);
  tile = cut(tile, size, work.next);
  if (tile) work.patches.push_back({work.next, std::move(tile)});
}

void laid(FRAME::Work &work) {
  work.after.layers[work.layer].tiles =
    with({work.after.size, nullptr}, work.patches);
  work.patches.clear();
  work.next = 0;
  ++work.layer;
}

auto chosen(const FRAME::Work &work) -> Selection {
  const Selection &held = work.before.selection;
  if (!held) return nullptr;
  return std::make_shared<const Mask>(
    shifted(*held, -work.frame.x, -work.frame.y, work.after.size));
}

}  // namespace

auto PIXELS::PICTURE::FRAME::begin(const Picture &picture, const Frame &frame)
  -> Work {
  Work work{picture, picture, frame};
  work.after.size = {frame.w, frame.h};
  work.edit = {FRAMED, picture, picture};
  return work;
}

auto PIXELS::PICTURE::FRAME::turn(Work &work, Whole tiles) -> Flag {
  const Whole all = PICTURE::tiles(work.after.size);
  while (work.layer < work.before.layers.size()) {
    const Tiles &old = work.before.layers[work.layer].tiles;
    if (!old.table) work.next = all;
    for (; tiles > 0 && work.next < all; --tiles, ++work.next)
      ::made(work, old);
    if (work.next < all) return false;
    ::laid(work);
  }
  work.after.selection = ::chosen(work);
  work.edit = edit(FRAMED, work.before, std::move(work.after));
  work.edit.corner = {work.frame.x, work.frame.y};
  return true;
}

auto PIXELS::PICTURE::FRAME::done(Work &work) -> Edit {
  return std::move(work.edit);
}
