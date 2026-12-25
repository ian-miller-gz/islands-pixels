// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "shapes.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SHAPES::Act;
using TOOLS::SHAPE::Box;
using TOOLS::SHAPE::Line;

auto boxed(const Act &act) -> Box {
  return TOOLS::SHAPE::box(act.from, act.to, act.choice.rule);
}

auto lined(const Act &act) -> Line {
  return {act.from, act.to, act.choice.rule, act.choice.pen.size};
}

template <typename Figure>
auto drawn(const Act &act, PICTURE::Size size) -> PICTURE::Mask {
  return TOOLS::SHAPE::mask(Figure{::boxed(act), act.choice.pen}, size);
}

struct Figure {
  STRING::Hot tool = "";
  auto (*extent)(const Act &) -> Box = ::boxed;
  auto (*mask)(const Act &, PICTURE::Size) -> PICTURE::Mask = nullptr;
};
const Figure FIGURES[] = {
  {SHAPES::RECTANGLE, ::boxed, ::drawn<TOOLS::SHAPE::Rectangle>},
  {SHAPES::ELLIPSE, ::boxed, ::drawn<TOOLS::SHAPE::Ellipse>},
  {SHAPES::LINE,
   [](const Act &act) { return TOOLS::SHAPE::extent(::lined(act)); },
   [](const Act &act, PICTURE::Size size) {
     return TOOLS::SHAPE::mask(::lined(act), size);
   }}};

auto figure(const Act &act) -> const Figure & {
  return *std::ranges::find(
    ::FIGURES, std::string_view(act.tool),
    [](const Figure &one) { return std::string_view(one.tool); });
}

}  // namespace

auto PIXELS::VIEWS::SHAPES::extent(const Act &act) -> Box {
  return ::figure(act).extent(act);
}

auto PIXELS::VIEWS::SHAPES::mask(const Act &act, PICTURE::Size size)
  -> PICTURE::Mask {
  return ::figure(act).mask(act, size);
}
