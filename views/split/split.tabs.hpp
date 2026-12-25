// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "split.internal.hpp"
#include "split.row.hpp"

namespace PIXELS::VIEWS::SPLIT {

constexpr STRING::Hot MORE = "region.more";
constexpr Float BEHIND = 36.0f;

struct Stated {
  Vector<Tab> tabs;
  Whole front = 0;
  Vector<Place> places;
  Vector<Whole> behind;
};
auto stated(Whole region) -> Stated &;

auto tab(Whole slot) -> String;

auto cross(Whole slot) -> String;

auto wanted(const String &text) -> Float;

void write(
  GUI::Handle page, Whole slot, const Place &place, const String &text,
  Flag front);

}  // namespace PIXELS::VIEWS::SPLIT
