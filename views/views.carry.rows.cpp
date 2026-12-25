// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "views.carry.internal.hpp"
#include "views.frame.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using TOOLS::CARRY::Slot;

auto slot(GUI::Handle document, STRING::Hot id) -> Slot {
  const auto [x, y] = GUI::GET::origin(document, id);
  const auto [w, h] = GUI::GET::measured(document, id);
  return {x, y, w, h};
}

auto named(const CARRY::Rack &rack, Whole place) -> String {
  const Whole row = place / rack.across, cell = place % rack.across;
  return *rack.cell == '\0'
           ? std::format("{}.{}", rack.list, row)
           : std::format("{}.{}{}{}", rack.list, row, rack.cell, cell);
}

}  // namespace

auto PIXELS::VIEWS::CARRY::slots(const Rack &rack, Whole first)
  -> Vector<Slot> {
  const Whole window = GUI::GET::window(rack.document, rack.list);
  const Whole before = first * rack.across, room = window * rack.across;
  Vector<Slot> places;
  for (Whole place = 0; place < room && before + place < rack.count; ++place)
    places.push_back(::slot(rack.document, ::named(rack, place).c_str()));
  return places;
}

auto PIXELS::VIEWS::CARRY::followed(
  const Rack &rack, TOOLS::CARRY::Pace &pace, TOOLS::CARRY::Point at) -> Whole {
  const Whole first = GUI::GET::first(rack.document, rack.list);
  if (rack.closed) return first;
  const Integer by = TOOLS::CARRY::scrolled(
    pace, VIEWS::GET::seconds(), ::slot(rack.document, rack.list),
    GUI::GET::pitch(rack.document, rack.list), at);
  if (by == 0) return first;
  const Whole window = GUI::GET::window(rack.document, rack.list);
  const Whole rows = (rack.count + rack.across - 1) / rack.across;
  const Whole most = rows > window ? rows - window : 0;
  const Whole next =
    by < 0 ? first - std::min<Whole>(first, 1) : std::min(first + 1, most);
  GUI::set(rack.document, rack.list, GUI::Scroll{next});
  return next;
}
