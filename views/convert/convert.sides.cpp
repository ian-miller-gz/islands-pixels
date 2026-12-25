// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "convert.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS::CONVERT;
}  // namespace

void PIXELS::VIEWS::CONVERT::light(
  GUI::Handle page, STRING::Hot id, Flag on, Flag able) {
  GUI::set(page, id, GUI::Style{!able ? IDLE : on ? LIT : REST});
}

auto PIXELS::VIEWS::CONVERT::own() -> Sides {
  const MAKER::Image &image = MAKER::GET::image();
  return image.source ? Sides{image.source->w, image.source->h} : Sides{};
}

auto PIXELS::VIEWS::CONVERT::most() -> Sides {
  const MAKER::Image &image = MAKER::GET::image();
  return image.source ? Sides{image.source->full.w, image.source->full.h}
                      : numbers().sides;
}

void PIXELS::VIEWS::CONVERT::begin() {
  const auto [w, h] = most();
  numbers().sides = PURE::SIZE::held(
    {w, h},
    PURE::SIZE::longest(own(), std::min(numbers().longest, std::max(w, h))));
}
