// SPDX-License-Identifier: AGPL-3.0-or-later
#include "grid.hpp"

#include <algorithm>

#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GRID::Shown;

constexpr STRING::Hot AREA = "Canvas", DOOR = "picture";
constexpr STRING::Hot PIXELLED = "Pixel grid", CELLED = "Cell grid";
constexpr Whole FIRST = 310, SECOND = 320;
constexpr Char ON = '1', OFF = '0';
constexpr Flag Shown::*KINDS[] = {&Shown::pixels, &Shown::cells};

auto able() -> Flag { return PRESS::GET::shown(SPLIT::GET::focus()); }

template <Flag Shown::*KIND>
auto turned() -> Flag {
  const Whole region = SPLIT::GET::focus();
  Shown shown = GRID::GET::shown(region);
  shown.*KIND = !(shown.*KIND);
  GRID::show(region, shown);
  return true;
}

auto ticked() -> Flag { return GRID::GET::shown(SPLIT::GET::focus()).pixels; }

auto row(STRING::Hot act, Char sign) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(sign)},
    .view = PRESS::VIEW};
}

auto got(Whole) -> String {
  String signs;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    for (const auto kind : ::KINDS)
      signs += GRID::GET::shown(region).*kind ? ::ON : ::OFF;
  return signs;
}

auto set(Whole document, const String &signs) -> Flag {
  const auto known = [](Char sign) { return sign == ::ON || sign == ::OFF; };
  if (
    signs.size() != SPLIT::REGIONS * std::size(::KINDS) ||
    !std::ranges::all_of(signs, known))
    return false;
  Whole place = 0;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    Shown shown;
    for (const auto kind : ::KINDS) shown.*kind = signs[place++] == ::ON;
    if (REGIONS::GET::document(region) == document) GRID::show(region, shown);
  }
  return true;
}

const Flag filed =
  HEARING::offer(
    HEARING::Act{::row(::PIXELLED, '"'), ::turned<&Shown::pixels>}) &&
  HEARING::offer(
    HEARING::Act{::row(::CELLED, '\''), ::turned<&Shown::cells>}) &&
  MENU::offer(
    {.menu = ::DOOR,
     .id = "grid.cells",
     .rank = ::FIRST,
     .act = GRID::raise,
     .able = ::able}) &&
  MENU::offer(
    {.menu = ::DOOR,
     .id = "grid.pixels",
     .rank = ::SECOND,
     .act = [] { static_cast<void>(::turned<&Shown::pixels>()); },
     .able = ::able,
     .ticked = ::ticked,
     .key = ::PIXELLED}) &&
  SESSION::VALUES::offer(
    {.key = "grids",
     .first = "1010",
     .whose = SESSION::VALUES::PICTURE,
     .get = ::got,
     .set = ::set});

}  // namespace
