// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>

#include <island/graphics/text/text.hpp>
#include <island/gui/nga.hpp>
#include <island/input.hpp>

#include "../../views.hpp"
#include "preview.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GUI::NGA::Pan;
using GUI::NGA::Wheel;

constexpr Float HALF = 0.5f;

struct Seat {
  Whole document = 0;
  Pan pan;
};
std::array<Seat, SPLIT::REGIONS> seats;
std::array<Float, SPLIT::REGIONS> sums{};

auto half(Whole region) -> VIEWPORT::Span {
  const Float by = ::HALF / Float(PREVIEW::GET::scale(region));
  const auto [w, h] = VIEWPORTS::GET::screen(region);
  return {w * by, h * by};
}

void dragged(Whole region) {
  const auto &[document, pan] = ::seats[region];
  const Pan now = GUI::NGA::GET::pan(SPLIT::GET::page(region), PREVIEW::BOARD);
  if (document == 0 || document != REGIONS::GET::document(region)) return;
  if (now.x == pan.x && now.y == pan.y) return;
  const VIEWPORT::Span half = ::half(region);
  PREVIEW::stand(region, {now.x + half.w, now.y + half.h});
}

void scrolled(Whole region, const Wheel &turn) {
  const Float by = -turn.turns * VIEWPORT::NOTCH * GFX::TEXT::GET::scale() /
                   Float(PREVIEW::GET::scale(region));
  const auto [x, y] = PREVIEW::GET::middle(region);
  PREVIEW::stand(
    region,
    turn.shift ? VIEWPORT::Point{x + by, y} : VIEWPORT::Point{x, y + by});
}

void wheeled(Whole region) {
  const Wheel turn =
    GUI::NGA::GET::wheel(SPLIT::GET::page(region), PREVIEW::BOARD);
  if (turn.turns == 0.0f || SPLIT::GET::under() == NONE) return;
  if (PREVIEW::carried() || PREVIEW::pulled(region)) return;
  if (!turn.control) return ::scrolled(region, turn);
  const Integer notches = VIEWPORT::notched(::sums[region], turn.turns);
  if (notches != 0) PREVIEW::turn(region, notches);
}

}  // namespace

auto PIXELS::VIEWS::PREVIEW::carried() -> Flag {
  const INPUT::Pointer &pointer = INPUT::GET::pointer();
  return pointer.middle || pointer.right;
}

void PIXELS::VIEWS::PREVIEW::move(Whole region) {
  if (REGIONS::GET::document(region) == 0) return;
  ::dragged(region);
  ::wheeled(region);
}

void PIXELS::VIEWS::PREVIEW::renew(Whole region) { ::seats[region] = {}; }

void PIXELS::VIEWS::PREVIEW::seat(Whole region) {
  const Whole document = REGIONS::GET::document(region);
  if (document == 0) return;
  const GUI::Handle page = SPLIT::GET::page(region);
  const auto body = SPLIT::GET::body(region);
  const VIEWPORT::Point corner = GET::corner(region);
  const Float scale = Float(GET::scale(region));
  const Pan pan = {(body.x - corner.x) / scale, (body.y - corner.y) / scale};
  GUI::NGA::set(page, BOARD, GUI::NGA::Zoom{scale / GFX::TEXT::GET::scale()});
  GUI::NGA::set(page, BOARD, pan);
  ::seats[region] = {document, pan};
}
