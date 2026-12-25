// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>

#include <island/graphics/text/text.hpp>
#include <island/gui/nga.hpp>

#include "../../views.hpp"
#include "canvas.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GUI::NGA::Wheel;

Flag plain = false;
std::array<Float, SPLIT::REGIONS> sums{};

void zoomed(Whole region, const Wheel &turn) {
  const Integer notches = VIEWPORT::notched(::sums[region], turn.turns);
  if (notches == 0) return;
  const Whole step = VIEWPORTS::GET::standing(region).step;
  VIEWPORTS::zoom(
    region, {turn.across, turn.down}, VIEWPORT::stepped(step, notches));
}

void scrolled(Whole region, const Wheel &turn) {
  const Float scale = VIEWPORT::scale(VIEWPORTS::GET::standing(region).step);
  const Float by =
    -turn.turns * VIEWPORT::NOTCH * GFX::TEXT::GET::scale() / scale;
  VIEWPORTS::pan(
    region, turn.shift ? VIEWPORT::Point{by, 0.0f} : VIEWPORT::Point{0.0f, by});
}

}  // namespace

void PIXELS::VIEWS::CANVAS::zooming(Flag plain) { ::plain = plain; }

auto PIXELS::VIEWS::CANVAS::GET::zooming() -> Flag { return ::plain; }

void PIXELS::VIEWS::CANVAS::wheel(Whole region) {
  const Wheel turn =
    GUI::NGA::GET::wheel(SPLIT::GET::page(region), PRESS::BOARD);
  if (turn.turns == 0.0f || carried() || SPLIT::GET::under() == NONE) return;
  if (REGIONS::GET::document(region) == 0) return;
  const Flag zooms = turn.control ? !::plain : ::plain && !turn.shift;
  zooms ? ::zoomed(region, turn) : ::scrolled(region, turn);
}
