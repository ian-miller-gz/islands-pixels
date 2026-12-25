// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "convert.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;
namespace SIZE = PURE::SIZE;
namespace REDUCE = PURE::REDUCE;

constexpr STRING::Hot WIDTH = "convert.width", HEIGHT = "convert.height";
constexpr STRING::Hot LOCK = "convert.lock", SOFT = "convert.soft";

constexpr STRING::Hot WAYS[] = {
  "convert.average", "convert.detail", "convert.nearest"};

void give(Sides sides) {
  Numbers &now = numbers();
  now.sides = SIZE::held(most(), sides);
  now.longest = std::max(now.sides.w, now.sides.h);
}

auto typed(GUI::Handle page, STRING::Hot id, Whole standing) -> Whole {
  const Integer given = NUMBER::given(page, id, Integer(standing));
  return Whole(std::max(given, Integer{1}));
}

void celled(GUI::Handle page) {
  const auto [w, h] = numbers().sides;
  const Flag locked = numbers().locked;
  if (const Whole wide = ::typed(page, ::WIDTH, w); wide != w)
    ::give(
      locked ? SIZE::down(own(), std::min(wide, most().w)) : Sides{wide, h});
  if (const Whole high = ::typed(page, ::HEIGHT, h); high != h)
    ::give(
      locked ? SIZE::across(own(), std::min(high, most().h)) : Sides{w, high});
}

void linked(GUI::Handle page) {
  Flag &locked = numbers().locked;
  if (GUI::GET::clicked(page, ::LOCK)) {
    locked = !locked;
    if (locked) ::give(SIZE::down(own(), numbers().sides.w));
  }
  light(page, ::LOCK, locked);
}

void readied(GUI::Handle page) {
  const Numbers &now = numbers();
  const Whole longest = std::max(most().w, most().h);
  for (const Whole side : SIZE::READY) {
    const String id = std::format("{}.{}", NAME, side);
    const Flag able = side <= longest;
    if (able && GUI::GET::clicked(page, id.c_str()))
      ::give(now.locked ? SIZE::longest(own(), side) : Sides{side, side});
    light(page, id.c_str(), side == std::max(now.sides.w, now.sides.h), able);
  }
}

void ways(GUI::Handle page) {
  Numbers &now = numbers();
  for (Whole way = 0; way < std::size(::WAYS); ++way)
    if (GUI::GET::clicked(page, ::WAYS[way])) now.way = REDUCE::Way(way);
  for (Whole way = 0; way < std::size(::WAYS); ++way)
    light(page, ::WAYS[way], way == Whole(now.way));
  now.soft = CELLS::ticked(page, ::SOFT, now.soft);
  CELLS::tick(page, ::SOFT, now.soft);
}

}  // namespace

void PIXELS::VIEWS::CONVERT::size(GUI::Handle page) {
  if (MAKER::GET::image().number != 0) {
    ::celled(page);
    ::linked(page);
    ::readied(page);
  }
  const Sides now = numbers().sides, end = most();
  NUMBER::write(page, {::WIDTH, Integer(now.w), 1, Integer(end.w)});
  NUMBER::write(page, {::HEIGHT, Integer(now.h), 1, Integer(end.h)});
  ::ways(page);
}
