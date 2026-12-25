// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "composite.join.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using COMPOSITE::JOIN::Work;

auto gone(const Work &work, const Layer &layer) -> Flag {
  const Vector<Layer> &joined = work.joined.layers;
  return layer.number != joined.front().number &&
         std::ranges::contains(joined, layer.number, &Layer::number);
}

auto made(Work &work) -> Edit {
  Picture after = work.before;
  Layer &lowest = after.layers[work.from];
  lowest.tiles = with({after.size, nullptr}, work.patches);
  lowest.facts.opacity = PALETTE::WHOLE;
  lowest.facts.blend = NORMAL;
  after.aimed = lowest.number;
  std::erase_if(
    after.layers, [&](const Layer &layer) { return ::gone(work, layer); });
  return edit(STACKED, work.before, std::move(after));
}

void laid(Work &work, Whole tile) {
  const COMPOSITE::Stack joined = COMPOSITE::stack(work.joined, tile, {});
  Tile made = COMPOSITE::laid(joined);
  if (!work.altered && !joined.empty())
    work.altered = COMPOSITE::JOIN::moved(work, tile, joined, made);
  if (made) work.patches.push_back({tile, std::move(made)});
}

}  // namespace

auto PIXELS::COMPOSITE::JOIN::begin(
  const Picture &picture, const Vector<Whole> &layers) -> Work {
  Work work{.before = picture, .joined = picture};
  work.joined.layers.clear();
  for (const Whole number : layers)
    work.joined.layers.push_back(layer(picture, number));
  work.from = place(picture, layers.front());
  work.to = place(picture, layers.back());
  work.edit = {STACKED, picture, picture};
  return work;
}

auto PIXELS::COMPOSITE::JOIN::turn(Work &work, Whole tiles) -> Flag {
  const Whole all = PICTURE::tiles(work.before.size);
  for (; tiles > 0 && work.next < all; --tiles, ++work.next)
    ::laid(work, work.next);
  if (work.next < all) return false;
  work.edit = ::made(work);
  return true;
}

auto PIXELS::COMPOSITE::JOIN::done(Work &work) -> Edit {
  return std::move(work.edit);
}

auto PIXELS::COMPOSITE::JOIN::altered(const Work &work) -> Flag {
  return work.altered;
}
