// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <utility>

#include "raised/raised.hpp"
#include "views.colour.internal.hpp"
#include "views.palette.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using COLOUR::Mark;
using COLOUR::Rider;
using COLOUR::state;
using COLOUR::Subject;
using PIXELS::PALETTE::Colour;
namespace HANDS = SESSION::COLOURS;

constexpr STRING::Hot PAGE = "palette";

constexpr RAISED::Control CONTROLS[] = {
  {PAGE, "palette.first"}, {PAGE, "palette.second"}, {PAGE, "palette.edit"}};

void (*const LAID[])(Colour) = {HANDS::first, HANDS::second, [](Colour) {}};

void laid(Colour colour) {
  const Colour before = COLOUR::GET::trial();
  ::LAID[state().subject.kind](colour);
  state().mark.colour = colour;
  if (colour != before) state().frames.changed = TEXTURE::GET::frame();
}

}  // namespace

auto PIXELS::VIEWS::COLOUR::state() -> Standing & {
  static Standing now;
  return now;
}

auto PIXELS::VIEWS::COLOUR::riders() -> Vector<Rider> & {
  static Vector<Rider> rows;
  return rows;
}

auto PIXELS::VIEWS::COLOUR::offer(const Rider &rider) -> Flag {
  riders().push_back(rider);
  return true;
}

void PIXELS::VIEWS::COLOUR::raise(const Subject &subject) {
  state().wanted = subject;
  state().asked = true;
  RAISED::raise(NAME, ::CONTROLS[subject.kind]);
  state().asked = false;
}

void PIXELS::VIEWS::COLOUR::give(Colour colour) {
  colour = VIEWS::PALETTE::held(colour);
  if (state().subject.kind == SWATCH) colour.alpha = PIXELS::PALETTE::WHOLE;
  const Mix mix = GET::now().mix;
  ::laid(colour);
  state().mark.mix = PIXELS::PALETTE::HSV::mix(colour, mix);
}

void PIXELS::VIEWS::COLOUR::give(const Mix &mix) {
  ::laid(
    VIEWS::PALETTE::held(
      PIXELS::PALETTE::HSV::colour(mix, GET::trial().alpha)));
  state().mark.mix = mix;
}

void PIXELS::VIEWS::COLOUR::call(const String &name) {
  state().mark.name = name;
}

void PIXELS::VIEWS::COLOUR::back(const Mark &mark) {
  ::laid(mark.colour);
  state().mark = mark;
}

auto PIXELS::VIEWS::COLOUR::begin() -> Flag {
  if (!std::exchange(state().asked, false)) return false;
  state().subject = state().wanted;
  state().stands = true;
  if (state().subject.kind == SWATCH) {
    const PIXELS::PALETTE::Swatch taken = swatch(state().subject);
    state().mark = {PIXELS::PALETTE::colour(taken), {}, taken.name};
  }
  const Colour colour = GET::trial();
  state().mark.mix = PIXELS::PALETTE::HSV::mix(colour, {});
  state().mark.colour = state().told = colour;
  state().first = state().mark;
  for (const Rider &rider : riders())
    if (rider.opened != nullptr) rider.opened(state().subject);
  return true;
}
