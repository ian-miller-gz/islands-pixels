// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using PIXELS::PALETTE::Channel;
using PIXELS::PALETTE::Colour;
using PIXELS::PALETTE::WHOLE;
using VIEWS::MARKS::Picture;
namespace HSV = PIXELS::PALETTE::HSV;

constexpr Whole LONG = Whole(WHOLE) + 1;
constexpr Whole SQUARE = 5;
constexpr Float MIDDLE = 0.5f;
constexpr Channel PALE = 0xcc;

auto grown(Whole x, Whole) -> Colour {
  return {WHOLE, WHOLE, WHOLE, Channel(x)};
}

auto faded(Whole x, Whole) -> Colour {
  return {WHOLE, WHOLE, WHOLE, Channel(WHOLE - x)};
}

auto darkened(Whole, Whole y) -> Colour { return {0, 0, 0, Channel(y)}; }

auto hued(Whole x, Whole) -> Colour {
  const Float along = (Float(x) + ::MIDDLE) / Float(::LONG);
  return HSV::colour({along * HSV::ROUND, 1.0f, 1.0f}, WHOLE);
}

auto checkered(Whole x, Whole y) -> Colour {
  const Flag light = (x / ::SQUARE + y / ::SQUARE) % 2 == 0;
  const Channel grey = light ? WHOLE : ::PALE;
  return {grey, grey, grey, WHOLE};
}

constexpr Picture PICTURES[] = {
  {"colour.fade", ::LONG, 1, ::faded},
  {"colour.shade", 1, ::LONG, ::darkened},
  {"colour.round", ::LONG, 1, ::hued},
  {"colour.growth", ::LONG, 1, ::grown},
  {"colour.checker", 208, 20, ::checkered},
  {"colour.sample", 38, 18, ::checkered}};

const Flag filed = [] {
  for (const Picture &picture : ::PICTURES)
    static_cast<void>(VIEWS::MARKS::offer(picture));
  return true;
}();

}  // namespace
