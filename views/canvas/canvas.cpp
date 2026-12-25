// SPDX-License-Identifier: AGPL-3.0-or-later
#include "canvas.hpp"

#include <array>

#include <island/graphics/text/text.hpp>
#include <island/gui/nga.hpp>
#include <island/gui/stroke.hpp>
#include <island/input.hpp>

#include "../../text.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GUI::NGA::Pan;
using GUI::SAC::STROKE::Mode;

constexpr STRING::Hot TITLE = "view.canvas", SIZE = "canvas.size";
constexpr Whole RANK = 1, SEATED = 950;

struct Seat {
  Whole document = 0;
  Pan pan;
};
std::array<Seat, SPLIT::REGIONS> seats;

void stood(Whole region) {
  ::seats[region] = {};
  GUI::SAC::STROKE::draw(
    SPLIT::GET::page(region),
    {.board = PRESS::BOARD, .name = PRESS::VIEW, .over = Mode::BOARD});
}

void carried(Whole region) {
  const auto &[document, pan] = ::seats[region];
  const Pan now = GUI::NGA::GET::pan(SPLIT::GET::page(region), PRESS::BOARD);
  if (document != REGIONS::GET::document(region)) return;
  if (now.x == pan.x && now.y == pan.y) return;
  const Whole step = VIEWPORTS::GET::standing(region).step;
  const VIEWPORT::Span screen = VIEWPORTS::GET::screen(region);
  VIEWPORTS::stand(
    region, {step, VIEWPORT::middle({now.x, now.y}, screen, step), false});
}

void turned(Whole region) {
  const Whole document = REGIONS::GET::document(region);
  if (document == 0) return;
  ::carried(region);
  CANVAS::wheel(region);
  if (region != SPLIT::GET::focus()) return;
  const auto [w, h] = SURFACE::GET::shown(document).size;
  FOOT::say(
    FOOT::SIZE,
    PIXELS::TEXT::fill(::SIZE, {std::to_string(w), std::to_string(h)}));
}

void seated(Whole region) {
  if (!PRESS::GET::shown(region)) return;
  const GUI::Handle page = SPLIT::GET::page(region);
  const Whole step = VIEWPORTS::GET::standing(region).step;
  const VIEWPORT::Point from = VIEWPORTS::GET::window(region).from;
  const Pan pan = {from.x, from.y};
  GUI::NGA::set(
    page, PRESS::BOARD,
    GUI::NGA::Zoom{VIEWPORT::scale(step) / GFX::TEXT::GET::scale()});
  GUI::NGA::set(page, PRESS::BOARD, pan);
  ::seats[region] = {REGIONS::GET::document(region), pan};
}

void seated() {
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) ::seated(region);
}

const Flag filed =
  SPLIT::offer(
    {.name = PRESS::VIEW,
     .title = ::TITLE,
     .body = PRESS::BOARD,
     .rank = ::RANK,
     .stood = ::stood,
     .turn = ::turned,
     .lay = CANVAS::lay}) &&
  VIEWS::offer(
    Turn{
      .name = PRESS::VIEW, .stage = TURN, .rank = ::SEATED, .turn = ::seated});

}  // namespace

auto PIXELS::VIEWS::CANVAS::carried() -> Flag {
  const INPUT::Pointer &pointer = INPUT::GET::pointer();
  return pointer.middle || pointer.right;
}
