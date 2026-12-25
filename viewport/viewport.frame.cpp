// SPDX-License-Identifier: AGPL-3.0-or-later
#include "viewport.frame.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWPORT;
using FRAME::Frame;
using FRAME::Grip;

struct Span {
  Float from = 0.0f, to = 0.0f;
};

auto across(const Frame &frame) -> Span {
  return {Float(frame.x), Float(frame.x) + Float(frame.w)};
}

auto down(const Frame &frame) -> Span {
  return {Float(frame.y), Float(frame.y) + Float(frame.h)};
}

auto met(const Span &span, Float at, Float unit) -> std::pair<Flag, Integer> {
  const Float reach = FRAME::REACH * unit;
  if (at < span.from - reach || at > span.to + reach) return {false, 0};
  const Flag narrow = span.to - span.from < FRAME::NARROW * unit;
  const Float inner = narrow ? 0.0f : reach;
  if (at < span.from + inner) return {true, -1};
  return {true, at > span.to - inner ? 1 : 0};
}

auto cut(const Span &span, Whole side) -> Span {
  const Float last = Float(side);
  return {std::clamp(span.from, 0.0f, last), std::clamp(span.to, 0.0f, last)};
}

}  // namespace

auto PIXELS::VIEWPORT::FRAME::grip(const Frame &frame, Point at, Float unit)
  -> Grip {
  const auto [beside, east] = ::met(::across(frame), at.x, unit);
  const auto [level, south] = ::met(::down(frame), at.y, unit);
  if (!beside || !level) return {};
  return {true, {east, south}};
}

auto PIXELS::VIEWPORT::FRAME::dimmed(const Frame &frame, Size picture)
  -> std::array<Window, PARTS> {
  const auto [west, east] = ::cut(::across(frame), picture.w);
  const auto [north, south] = ::cut(::down(frame), picture.h);
  const Float w = Float(picture.w), h = Float(picture.h);
  return {
    {{{0.0f, 0.0f}, {w, north}},
     {{0.0f, south}, {w, h}},
     {{0.0f, north}, {west, south}},
     {{east, north}, {w, south}}}};
}

auto PIXELS::VIEWPORT::FRAME::nearest(Point at) -> Cell {
  return {Integer(std::lround(at.x)), Integer(std::lround(at.y))};
}
