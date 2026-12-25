// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "composite.changed.internal.hpp"
#include "composite.fade.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

constexpr Whole STRIDE = 32;

auto bent(const Layer &layer) -> Flag {
  const Blend blend = layer.facts.blend;
  return COMPOSITE::seen(layer) &&
         (blend == OVERLAY || blend == DARKEN || blend == LIGHTEN);
}

}  // namespace

auto PIXELS::COMPOSITE::FADE::at(
  const Picture &picture, Whole layer, Channel opacity) -> Picture {
  Picture made = picture;
  const Whole place = PICTURE::place(picture, layer);
  if (place == NONE) return made;
  made.aimed = layer;
  made.layers[place].facts.opacity = opacity;
  return made;
}

auto PIXELS::COMPOSITE::FADE::alike(
  const Picture &one, const Picture &other, Whole layer) -> Flag {
  const Whole place = PICTURE::place(other, layer);
  if (one.size != other.size || place == NONE) return false;
  const Picture made = at(one, layer, other.layers[place].facts.opacity);
  const Middle middle = parted(made, other);
  return middle.before.empty() && middle.after.empty();
}

auto PIXELS::COMPOSITE::FADE::knots(const Picture &picture, Whole layer)
  -> Vector<Channel> {
  const Whole place = PICTURE::place(picture, layer);
  const auto from = picture.layers.begin() +
                    Integer(std::min(place, picture.layers.size() - 1)) + 1;
  Vector<Channel> knots{0};
  if (std::any_of(from, picture.layers.end(), ::bent))
    for (Whole knot = ::STRIDE; knot < PALETTE::WHOLE; knot += ::STRIDE)
      knots.push_back(Channel(knot));
  knots.push_back(PALETTE::WHOLE);
  return knots;
}

auto PIXELS::COMPOSITE::FADE::step(
  const Vector<Channel> &knots, Channel opacity) -> Step {
  const auto above = std::upper_bound(knots.begin(), knots.end() - 1, opacity);
  const Whole knot = Whole(above - knots.begin()) - 1;
  const Float from = knots[knot], to = knots[knot + 1];
  return {knot, (Float(opacity) - from) / (to - from)};
}
