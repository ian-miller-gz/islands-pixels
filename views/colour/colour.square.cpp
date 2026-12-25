// SPDX-License-Identifier: AGPL-3.0-or-later
#include "colour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace HSV = PIXELS::PALETTE::HSV;

constexpr STRING::Hot BOARD = "colour.square", HUE = "colour.hue";
constexpr PIXELS::PALETTE::Channel WHOLE = PIXELS::PALETTE::WHOLE;

void taken(GUI::Handle page) {
  const COLOUR::Spot spot = COLOUR::spot(page, ::BOARD);
  if (spot.pulled)
    COLOUR::give(HSV::square(spot.across, spot.down, COLOUR::GET::now().mix));
}

void shown(GUI::Handle page) {
  const HSV::Mix mix = COLOUR::GET::now().mix;
  GUI::set(
    page, ::HUE, CELLS::coloured(HSV::colour({mix.hue, 1.0f, 1.0f}, ::WHOLE)));
  COLOUR::mark(
    page, ::BOARD, "colour.ring", {mix.saturation, 1.0f - mix.value});
}

}  // namespace

auto PIXELS::VIEWS::COLOUR::square() -> Part { return {::taken, ::shown}; }
