// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../views.hpp"
#include "preview.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Act;

constexpr STRING::Hot AREA = "Views", TITLE = "Preview";
constexpr Whole UNDER = 7;

template <Whole SIZE>
auto sized() -> Flag {
  if (!PREVIEW::carried()) PREVIEW::choose(SPLIT::GET::focus(), SIZE);
  return true;
}

template <Integer TURNS>
auto stepped() -> Flag {
  if (!PREVIEW::carried()) PREVIEW::turn(SPLIT::GET::focus(), TURNS);
  return true;
}

auto shown() -> Flag {
  SPLIT::show(SPLIT::GET::focus(), PREVIEW::VIEW);
  return true;
}

auto toggled() -> Flag {
  if (!PREVIEW::GET::shown(SPLIT::LOWER)) {
    SPLIT::show(SPLIT::LOWER, PREVIEW::VIEW, false);
    return true;
  }
  const STRING::Hot before = SPLIT::GET::before(SPLIT::LOWER);
  const Flag shut = *before == '\0';
  SPLIT::show(SPLIT::LOWER, shut ? PRESS::VIEW : before);
  if (shut) SPLIT::open(false);
  return true;
}

auto row(STRING::Hot act, Char sign, Flag repeats = false) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(sign)},
    .repeats = repeats,
    .view = PREVIEW::VIEW};
}

const Act ACTS[] = {
  {{.area = ::AREA, .act = ::TITLE, .chord = {.code = '2', .control = true}},
   ::shown},
  {{.area = ::AREA,
    .act = "Preview below",
    .chord = {.action = INPUT::KEYS::HOTKEY, .code = ::UNDER}},
   ::toggled},
  {::row("1x", '1'), ::sized<1>},
  {::row("2x", '2'), ::sized<2>},
  {::row("3x", '3'), ::sized<3>},
  {::row("4x", '4'), ::sized<4>},
  {::row("Best", '0'), ::sized<VIEWPORT::PREVIEW::BEST>},
  {::row("Larger", '+', true), ::stepped<1>},
  {::row("Larger", '=', true), ::stepped<1>},
  {::row("Smaller", '-', true), ::stepped<-1>}};

const Flag filed = std::ranges::all_of(
  ::ACTS, [](const Act &act) { return HEARING::offer(act); });

}  // namespace
