// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>

#include "../raised/raised.menu.hpp"
#include "split.internal.hpp"
#include "split.tabs.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot MENUS[] = {"split.upper", "split.lower"};

auto shows(const SPLIT::Stated &now, Whole tab) -> Flag {
  return std::ranges::contains(now.places, tab, &SPLIT::Place::tab);
}

void told(void (*act)(Whole, Whole), Whole region, Whole number) {
  if (act != nullptr) act(region, number);
}

void raised(Whole region) {
  SPLIT::Stated &now = SPLIT::stated(region);
  Vector<MENU::Item> items;
  now.behind.clear();
  for (Whole tab = 0; tab < now.tabs.size(); ++tab) {
    if (::shows(now, tab)) continue;
    now.behind.push_back(now.tabs[tab].number);
    items.push_back({.text = now.tabs[tab].text});
  }
  MENU::raise(::MENUS[region], items, {SPLIT::PAGES[region], SPLIT::MORE});
}

auto pressed(Whole region, Whole slot) -> Flag {
  const GUI::Handle page = SPLIT::GET::page(region);
  const SPLIT::Stated &now = SPLIT::stated(region);
  const Whole number = now.tabs[now.places[slot].tab].number;
  if (GUI::GET::clicked(page, SPLIT::cross(slot).c_str()))
    return ::told(SPLIT::taker().crossed, region, number), true;
  if (GUI::GET::clicked(page, SPLIT::tab(slot).c_str()))
    return ::told(SPLIT::taker().front, region, number), true;
  return false;
}

}  // namespace

auto PIXELS::VIEWS::SPLIT::stated(Whole region) -> Stated & {
  static std::array<Stated, REGIONS> stated;
  return stated[region];
}

void PIXELS::VIEWS::SPLIT::tabs(
  Whole region, const Vector<Tab> &tabs, Whole front) {
  if (region >= REGIONS) return;
  stated(region).tabs = tabs;
  stated(region).front = front;
}

void PIXELS::VIEWS::SPLIT::turn(Whole region) {
  const SPLIT::Stated &now = SPLIT::stated(region);
  if (const Whole at = MENU::taken(::MENUS[region]); at < now.behind.size())
    ::told(taker().front, region, now.behind[at]);
  if (GUI::GET::clicked(GET::page(region), MORE)) ::raised(region);
  for (Whole slot = 0; slot < now.places.size(); ++slot)
    if (now.places[slot].tab < now.tabs.size() && ::pressed(region, slot))
      return;
}
