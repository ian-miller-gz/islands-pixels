// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.settings.hpp"

#include <algorithm>
#include <string_view>

#include "../cartridge.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SETTINGS::Page;

Whole front = SETTINGS::THEME;

auto filed() -> Vector<Page> & {
  static Vector<Page> rows;
  return rows;
}

auto stands() -> Flag {
  return std::string_view(RAISED::GET::standing()) == SETTINGS::NAME;
}

}  // namespace

auto PIXELS::VIEWS::SETTINGS::offer(const Page &page) -> Flag {
  Vector<Page> &pages = ::filed();
  const auto at = std::ranges::upper_bound(pages, page.rank, {}, &Page::rank);
  pages.insert(at, page);
  return true;
}

void PIXELS::VIEWS::SETTINGS::raise(Whole rank) {
  if (!std::ranges::contains(::filed(), rank, &Page::rank)) return;
  ::front = rank;
  if (!::stands()) RAISED::raise(NAME, DOOR);
}

void PIXELS::VIEWS::SETTINGS::lower() {
  if (::stands()) RAISED::lower();
}

auto PIXELS::VIEWS::SETTINGS::GET::standing() -> Whole {
  return ::stands() ? ::front : NONE;
}

auto PIXELS::VIEWS::SETTINGS::GET::page() -> const Page & {
  return *std::ranges::find(::filed(), ::front, &Page::rank);
}

auto PIXELS::VIEWS::SETTINGS::GET::pages() -> const Vector<Page> & {
  return ::filed();
}
