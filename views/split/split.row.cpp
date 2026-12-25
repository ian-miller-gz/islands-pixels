// SPDX-License-Identifier: AGPL-3.0-or-later
#include "split.row.hpp"

#include <algorithm>
#include <numeric>

namespace {
using namespace PIXELS::VIEWS;

constexpr Float NARROW = 48.0f;

auto fits(const Vector<Float> &wants, Float room) -> Flag {
  const Float gaps = Float(wants.size()) * SPLIT::APART;
  return wants.size() <= SPLIT::TABS &&
         std::accumulate(wants.begin(), wants.end(), gaps) <= room;
}

auto chosen(const Vector<Float> &wants, Whole front, Float room)
  -> Vector<Whole> {
  Vector<Whole> tabs;
  if (front < wants.size()) {
    tabs.push_back(front);
    room -= wants[front] + SPLIT::APART;
  }
  for (Whole tab = 0; tab < wants.size(); ++tab) {
    if (tab == front) continue;
    if (tabs.size() == SPLIT::TABS || wants[tab] > room) break;
    tabs.push_back(tab);
    room -= wants[tab] + SPLIT::APART;
  }
  std::ranges::sort(tabs);
  return tabs;
}

}  // namespace

auto PIXELS::VIEWS::SPLIT::rowed(
  const Vector<Float> &wants, Whole front, Float room, Float more)
  -> Vector<Place> {
  const Flag fits = ::fits(wants, room);
  const Float left = fits ? room : room - more;
  if (!fits && left < ::NARROW) return {};
  Vector<Place> places;
  Float x = 0.0f;
  for (const Whole tab : ::chosen(wants, front, left)) {
    places.push_back({tab, x, std::min(wants[tab], left)});
    x += places.back().w + APART;
  }
  return places;
}
