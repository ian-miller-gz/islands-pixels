// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../views.hpp"
#include "canvas.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Act;
using VIEWPORT::Step;

constexpr STRING::Hot AREA = "Canvas", VIEWED = "Views", TITLE = "Canvas";

auto region() -> Whole {
  const Whole one = SPLIT::GET::focus();
  return REGIONS::GET::document(one) == 0 || CANVAS::carried() ? NONE : one;
}

auto zoomed(Whole region, Whole step) -> Flag {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (hover.over && hover.region == region)
    VIEWPORTS::zoom(region, hover.at, step);
  else
    VIEWPORTS::zoom(region, step);
  return true;
}

template <Whole UP>
auto stood() -> Flag {
  const Whole one = ::region();
  return one != NONE && ::zoomed(one, VIEWPORT::placed(Step{UP}));
}

template <Integer TURNS>
auto stepped() -> Flag {
  const Whole one = ::region();
  if (one == NONE) return false;
  const Whole step = VIEWPORTS::GET::standing(one).step;
  return ::zoomed(one, VIEWPORT::stepped(step, TURNS));
}

auto fitted() -> Flag {
  const Whole one = ::region();
  if (one != NONE) VIEWPORTS::stand(one, {});
  return one != NONE;
}

auto shown() -> Flag {
  SPLIT::show(SPLIT::GET::focus(), PRESS::VIEW);
  return true;
}

auto row(STRING::Hot act, Char sign, Flag repeats = false) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(sign)},
    .repeats = repeats,
    .view = PRESS::VIEW};
}

const Act ACTS[] = {
  {::row("Zoom in", '+', true), ::stepped<1>},
  {::row("Zoom in", '=', true), ::stepped<1>},
  {::row("Zoom out", '-', true), ::stepped<-1>},
  {::row("Fit", '0'), ::fitted},
  {::row("100 %", '1'), ::stood<1>},
  {::row("200 %", '2'), ::stood<2>},
  {::row("400 %", '3'), ::stood<4>},
  {::row("800 %", '4'), ::stood<8>},
  {::row("1600 %", '5'), ::stood<16>},
  {::row("3200 %", '6'), ::stood<32>},
  {{.area = ::VIEWED, .act = ::TITLE, .chord = {.code = '1', .control = true}},
   ::shown}};

const Flag filed = std::ranges::all_of(
  ::ACTS, [](const Act &act) { return HEARING::offer(act); });

}  // namespace
