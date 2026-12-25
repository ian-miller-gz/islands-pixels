// SPDX-License-Identifier: AGPL-3.0-or-later
#include "settings.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot TAB = ".tab", CHOSEN = "selected", REST = "place";

auto panel(const SETTINGS::Page &one) -> String {
  return String(SETTINGS::NAME) + "." + one.name;
}

}  // namespace

void PIXELS::VIEWS::SETTINGS::press(GUI::Handle page) {
  for (const Page &one : GET::pages())
    if (GUI::GET::clicked(page, (::panel(one) + ::TAB).c_str()))
      raise(one.rank);
}

void PIXELS::VIEWS::SETTINGS::show(GUI::Handle page) {
  const Flag many = GET::pages().size() > 1;
  for (const Page &one : GET::pages()) {
    const Flag front = one.rank == GET::page().rank;
    const String name = ::panel(one), tab = name + ::TAB;
    GUI::set(page, name.c_str(), GUI::Visibility{front});
    GUI::set(page, tab.c_str(), GUI::Visibility{many});
    GUI::set(page, tab.c_str(), GUI::Style{front ? ::CHOSEN : ::REST});
  }
}
