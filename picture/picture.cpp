// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "picture.hpp"

namespace {
using namespace PIXELS;

constexpr STRING::Hot FIRST = "Layer 1";

auto held(Whole side) -> Whole {
  return std::clamp<Whole>(side, 1, PICTURE::MOST);
}

}  // namespace

auto PIXELS::PICTURE::create(Size size) -> Picture {
  Picture picture;
  picture.size = {::held(size.w), ::held(size.h)};
  picture.layers.push_back(
    {picture.aimed, {.name = ::FIRST}, {picture.size, nullptr}});
  return picture;
}

auto PIXELS::PICTURE::place(const Picture &picture, Whole layer) -> Whole {
  const auto &layers = picture.layers;
  const auto found = std::ranges::find(layers, layer, &Layer::number);
  return found == layers.end() ? NONE : Whole(found - layers.begin());
}

auto PIXELS::PICTURE::layer(const Picture &picture, Whole layer)
  -> const Layer & {
  Whole found = place(picture, layer);
  if (found == NONE) found = place(picture, picture.aimed);
  return found == NONE ? picture.layers.back() : picture.layers[found];
}

auto PIXELS::PICTURE::barred(const Picture &picture, Whole layer) -> Bar {
  const Layer &held = PICTURE::layer(picture, layer);
  if (held.facts.shown && !held.facts.locked) return {};
  return {held.number, !held.facts.shown, held.facts.locked};
}
