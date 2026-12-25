// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "colour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PIXELS::PALETTE::Channel;
using PIXELS::PALETTE::Colour;
namespace HSV = PIXELS::PALETTE::HSV;

constexpr Float FULL = Float(PIXELS::PALETTE::WHOLE);

void hued(Float along) {
  HSV::Mix mix = COLOUR::GET::now().mix;
  mix.hue = along * HSV::ROUND;
  COLOUR::give(mix);
}

void cleared(Float along) {
  const COLOUR::Mark now = COLOUR::GET::now();
  Colour colour = now.colour;
  colour.alpha = Channel(std::lround(along * ::FULL));
  COLOUR::back({colour, now.mix, now.name});
}

struct Strip {
  STRING::Hot board = "", mark = "";
  void (*take)(Float along) = nullptr;
  auto (*along)(const COLOUR::Mark &now) -> Float = nullptr;
};
constexpr Strip STRIPS[] = {
  {"colour.hues", "colour.hues.mark", ::hued,
   [](const COLOUR::Mark &now) { return now.mix.hue / HSV::ROUND; }},
  {"colour.alphas", "colour.alphas.mark", ::cleared,
   [](const COLOUR::Mark &now) { return Float(now.colour.alpha) / ::FULL; }}};

void taken(GUI::Handle page) {
  for (const Strip &strip : ::STRIPS)
    if (const auto spot = COLOUR::spot(page, strip.board); spot.pulled)
      strip.take(spot.across);
}

void shown(GUI::Handle page) {
  const COLOUR::Mark now = COLOUR::GET::now();
  for (const auto &[board, mark, take, along] : ::STRIPS)
    COLOUR::mark(page, board, mark, {.across = along(now)});
  Colour whole = now.colour;
  whole.alpha = PIXELS::PALETTE::WHOLE;
  GUI::set(page, "colour.alphas.ink", CELLS::coloured(whole));
  GUI::set(
    page, "colour.alphas",
    GUI::Visibility{COLOUR::GET::subject().kind != COLOUR::SWATCH});
}

}  // namespace

auto PIXELS::VIEWS::COLOUR::strips() -> Part { return {::taken, ::shown}; }
