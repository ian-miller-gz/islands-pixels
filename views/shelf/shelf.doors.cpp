// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

auto owned() -> Flag {
  return SHELF::filled() &&
         SESSION::LIBRARY::own(SHELF::shown().name) != nullptr;
}

const MENU::Row ROWS[] = {
  {.menu = SHELF::PAGE,
   .id = "shelf.palettes",
   .rank = 10,
   .act = SHELF::raise},
  {.menu = SHELF::PAGE,
   .id = "shelf.save",
   .rank = 30,
   .act = SHELF::keep,
   .able = SHELF::GET::able},
  {.menu = SHELF::PAGE,
   .id = "shelf.saveas",
   .rank = 40,
   .act = SHELF::keepas,
   .able = SHELF::GET::able},
  {.menu = SHELF::PAGE,
   .id = "shelf.delete",
   .rank = 330,
   .act = SHELF::remove,
   .able = ::owned}};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

}  // namespace
