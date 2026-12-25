// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::TOOLS::CARRY {

constexpr Float SLACK = 6.0f;
constexpr Float REST = 0.36f;
constexpr Float BEAT = 0.12f;

enum Flow { DOWN, ACROSS };

struct Point {
  Float x = 0.0f, y = 0.0f;
};

struct Slot {
  Float x = 0.0f, y = 0.0f, w = 0.0f, h = 0.0f;
};

struct Pace {
  Float waited = 0.0f;
  Flag going = false;
};

auto begun(Point from, Point at) -> Flag;

auto gap(const Vector<Slot> &slots, Point at, Flow flow) -> Whole;

auto stirs(Whole from, Whole gap) -> Flag;

auto landed(Whole from, Whole gap) -> Whole;

auto line(
  const Vector<Slot> &slots, Whole gap, Flow flow, Float thick, Point at)
  -> Slot;

auto scrolled(Pace &pace, Float seconds, const Slot &list, Float row, Point at)
  -> Integer;

}  // namespace PIXELS::TOOLS::CARRY
