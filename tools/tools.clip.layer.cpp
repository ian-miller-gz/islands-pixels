// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "tools.clip.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using TOOLS::CLIP::Clip;

auto home(const Clip &clip, Cell at, Size size) -> Flag {
  return at == Cell{} && clip.size == size;
}

auto laid(const Clip &clip, Cell at, Size size) -> Tiles {
  if (::home(clip, at, size)) return clip.tiles;
  const Integer w = Integer(clip.size.w), h = Integer(clip.size.h);
  Vector<Patch> patches;
  for (const Whole tile : met(size, {at, {at.x + w, at.y + h}})) {
    const Tile made =
      regathered(clip.tiles, {-at.x, -at.y}, across(size), tile);
    if (made) patches.push_back({tile, cut(made, size, tile)});
  }
  return with({size, nullptr}, patches);
}

}  // namespace

auto PIXELS::TOOLS::CLIP::taken(const Layer &layer) -> Clip {
  const Size size = layer.tiles.size;
  return {
    .tiles = layer.tiles,
    .mask = std::make_shared<const Mask>(rest({size, {}})),
    .size = size,
    .whole = true,
    .facts = layer.facts};
}

auto PIXELS::TOOLS::CLIP::layered(
  const Clip &clip, Cell at, const Picture &picture) -> Layer {
  Layer made = STACK::blank(picture);
  if (clip.whole) {
    made.facts = clip.facts;
    made.facts.name = STACK::named(picture, clip.facts.name);
    made.facts.locked = false;
  }
  made.tiles = ::laid(clip, at, picture.size);
  return made;
}
