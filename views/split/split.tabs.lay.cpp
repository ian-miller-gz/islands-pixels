// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "split.cross.hpp"
#include "split.internal.hpp"
#include "split.tabs.hpp"

void PIXELS::VIEWS::SPLIT::row(Whole region, Float west, Float east) {
  Stated &now = stated(region);
  const auto front = std::ranges::find(now.tabs, now.front, &Tab::number);
  Vector<Float> wants;
  for (const Tab &tab : now.tabs) wants.push_back(wanted(tab.text));
  now.places =
    rowed(wants, Whole(front - now.tabs.begin()), east - west, BEHIND + APART);
  const GUI::Handle page = GET::page(region);
  for (Whole slot = 0; slot < TABS; ++slot)
    if (slot >= now.places.size()) {
      put(page, tab(slot), 0.0f, 0.0f);
    } else {
      Place place = now.places[slot];
      const Tab &shown = now.tabs[place.tab];
      place.x += west;
      write(page, slot, place, shown.text, shown.number == now.front);
      east = place.x + place.w + APART;
    }
  const Whole count = now.tabs.size() - now.places.size();
  if (now.places.empty()) east = west;
  put(page, MORE, east, count > 0 ? BEHIND : 0.0f);
  GUI::set(page, MORE, GUI::Text{std::format("+{}", count)});
}

auto PIXELS::VIEWS::SPLIT::GET::cross(Whole region, Whole number) -> Cross {
  const Stated &now = stated(region);
  for (Whole slot = 0; slot < now.places.size(); ++slot)
    if (const Whole tab = now.places[slot].tab;
        tab < now.tabs.size() && now.tabs[tab].number == number)
      return {PAGES[region], SPLIT::cross(slot)};
  return {};
}
