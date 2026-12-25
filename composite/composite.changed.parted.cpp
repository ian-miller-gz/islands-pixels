// SPDX-License-Identifier: AGPL-3.0-or-later
#include "composite.changed.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

auto pieced(const Picture &before, const Picture &after, const Layer &layer)
  -> Flag {
  const auto over = [&](const Picture &picture) {
    return picture.piece && picture.piece->layer == layer.number;
  };
  return before.piece != after.piece && (over(before) || over(after));
}

}  // namespace

auto PIXELS::COMPOSITE::seen(const Layer &layer) -> Flag {
  return layer.facts.shown && layer.facts.opacity != 0;
}

auto PIXELS::COMPOSITE::alike(const Layer &one, const Layer &other) -> Flag {
  if (!seen(one) && !seen(other)) return true;
  return one.number == other.number && seen(one) == seen(other) &&
         one.facts.opacity == other.facts.opacity &&
         one.facts.blend == other.facts.blend;
}

auto PIXELS::COMPOSITE::parted(const Picture &before, const Picture &after)
  -> Middle {
  const auto same = [&](const Layer &one, const Layer &other) {
    if (!alike(one, other)) return false;
    return !seen(one) || (one.tiles.table == other.tiles.table &&
                          !::pieced(before, after, one));
  };
  Middle middle{before.layers, after.layers};
  auto &[one, other] = middle;
  while (!one.empty() && !other.empty() && same(one.front(), other.front())) {
    one = one.subspan(1);
    other = other.subspan(1);
  }
  while (!one.empty() && !other.empty() && same(one.back(), other.back())) {
    one = one.first(one.size() - 1);
    other = other.first(other.size() - 1);
  }
  return middle;
}
