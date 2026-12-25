// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.size.hpp"

#include <algorithm>

namespace {

auto followed(Whole side, Whole own, Whole other) -> Whole {
  return std::max<Whole>((2 * side * other + own) / (2 * own), 1);
}

}  // namespace

auto PIXELS::CONVERT::SIZE::across(Sides source, Whole h) -> Sides {
  return {::followed(h, source.h, source.w), h};
}

auto PIXELS::CONVERT::SIZE::down(Sides source, Whole w) -> Sides {
  return {w, ::followed(w, source.w, source.h)};
}

auto PIXELS::CONVERT::SIZE::longest(Sides source, Whole side) -> Sides {
  return source.w < source.h ? across(source, side) : down(source, side);
}

auto PIXELS::CONVERT::SIZE::held(Sides most, Sides sides) -> Sides {
  return {
    std::clamp<Whole>(sides.w, 1, most.w),
    std::clamp<Whole>(sides.h, 1, most.h)};
}
