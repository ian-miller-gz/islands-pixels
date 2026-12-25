// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "palette.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Act;
using PIXELS::PALETTE::Colour;
namespace SWATCHES = PIXELS::PALETTE;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace COLOURS = SESSION::COLOURS;

constexpr STRING::Hot AREA = "Palette";
constexpr Colour BLACK = {.alpha = SWATCHES::WHOLE};
constexpr Colour WHITE = {
  SWATCHES::WHOLE, SWATCHES::WHOLE, SWATCHES::WHOLE, SWATCHES::WHOLE};

auto swapped() -> Flag {
  COLOURS::swap();
  return true;
}

auto reset() -> Flag {
  COLOURS::first(::BLACK);
  COLOURS::second(::WHITE);
  return true;
}

template <Integer BY>
auto stepped() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  const SWATCHES::Palette &palette = VIEWS::PALETTE::shown();
  if (palette.swatches.empty()) return front != 0;
  const Integer last = Integer(palette.swatches.size()) - 1;
  const Whole aimed = VIEWS::PALETTE::GET::aimed(front);
  VIEWS::PALETTE::choose(
    front, aimed == NONE
             ? SWATCHES::nearest(palette, COLOURS::GET::first())
             : Whole(std::clamp<Integer>(Integer(aimed) + BY, 0, last)));
  return true;
}

auto followed(Colour hand, const SWATCHES::Turned &turned) -> Colour {
  const Colour opaque = {hand.red, hand.green, hand.blue, SWATCHES::WHOLE};
  if (opaque != turned.from) return hand;
  return {turned.to.red, turned.to.green, turned.to.blue, hand.alpha};
}

void told(const DOCUMENTS::Told &told) {
  const auto &[document, way, edit, touched] = told;
  const Flag back = way == DOCUMENTS::UNDONE;
  const SWATCHES::Turned turned = SWATCHES::turned(
    back ? edit.after.palette : edit.before.palette,
    back ? edit.before.palette : edit.after.palette);
  if (!turned.any) return;
  COLOURS::first(::followed(COLOURS::GET::first(), turned));
  COLOURS::second(::followed(COLOURS::GET::second(), turned));
}

auto row(STRING::Hot act, Char sign, Flag repeats = false) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(sign)},
    .repeats = repeats};
}

const Act ACTS[] = {
  {::row("Swap colours", 'X'), ::swapped},
  {::row("Black and white", 'D'), ::reset},
  {::row("Swatch before", ',', true), ::stepped<-1>},
  {::row("Swatch after", '.', true), ::stepped<1>}};

const Flag filed =
  std::ranges::all_of(
    ::ACTS, [](const Act &act) { return HEARING::offer(act); }) &&
  DOCUMENTS::offer({.name = "palette.hands", .told = ::told});

}  // namespace
