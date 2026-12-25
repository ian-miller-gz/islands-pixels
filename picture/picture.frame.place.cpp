// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "picture.frame.hpp"

namespace {

using namespace PIXELS;
using PICTURE::FRAME::FAR;

auto placed(Integer from, Whole was, Whole now, Whole place) -> Integer {
  const Integer room = Integer(was) - Integer(now);
  return std::clamp(from + Integer(place) * room / 2, -::FAR, ::FAR);
}

}  // namespace

auto PIXELS::PICTURE::FRAME::placed(
  const Frame &from, Whole w, Whole h, Place place) -> Frame {
  const Whole wide = std::clamp<Whole>(w, 1, MOST);
  const Whole high = std::clamp<Whole>(h, 1, MOST);
  return {
    ::placed(from.x, from.w, wide, place.across),
    ::placed(from.y, from.h, high, place.down), wide, high};
}
