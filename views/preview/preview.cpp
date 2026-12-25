// SPDX-License-Identifier: AGPL-3.0-or-later
#include "preview.hpp"

#include <array>
#include <utility>

#include <island/gui/stroke.hpp>

#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GUI::SAC::STROKE::Mode;

constexpr STRING::Hot TITLE = "view.preview";
constexpr Whole RANK = 2, SEATED = 955;

std::array<Flag, SPLIT::REGIONS> follows{};

void joined(Whole region, Flag on) {
  if (std::exchange(::follows[region], on) != on) REGIONS::follow(region, on);
}

void stood(Whole region) {
  PREVIEW::renew(region);
  GUI::SAC::STROKE::draw(
    SPLIT::GET::page(region),
    {.board = PREVIEW::BOARD, .name = PREVIEW::VIEW, .over = Mode::BOARD});
}

void left(Whole region) {
  PREVIEW::release(region);
  ::joined(region, false);
}

void turned(Whole region) {
  const Whole other = region == SPLIT::UPPER ? SPLIT::LOWER : SPLIT::UPPER;
  ::joined(region, PRESS::GET::shown(other));
  PREVIEW::head(region);
  PREVIEW::move(region);
  PREVIEW::pull(region);
}

void lain(Whole region, GFX::Pass &pass) {
  const auto [x, y, w, h] = SPLIT::GET::body(region);
  const Whole document = REGIONS::GET::document(region);
  if (document == 0 || w <= 0.0f || h <= 0.0f) return;
  const auto [left, top] = PREVIEW::GET::corner(region);
  SURFACE::lay(
    region,
    {.document = document,
     .crop = {x, y, w, h},
     .left = left,
     .top = top,
     .scale = Float(PREVIEW::GET::scale(region)),
     .checkered = false,
     .bare = true},
    pass);
}

void seated() {
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    if (!PREVIEW::GET::shown(region)) continue;
    if (!PREVIEW::pulled(region)) PREVIEW::follow(region);
    PREVIEW::seat(region);
    PREVIEW::window(region);
  }
}

const Flag filed = SPLIT::offer(
                     {.name = PREVIEW::VIEW,
                      .title = ::TITLE,
                      .body = PREVIEW::BOARD,
                      .rank = ::RANK,
                      .stood = ::stood,
                      .left = ::left,
                      .turn = ::turned,
                      .lay = ::lain}) &&
                   VIEWS::offer(
                     Turn{
                       .name = PREVIEW::VIEW,
                       .stage = TURN,
                       .rank = ::SEATED,
                       .turn = ::seated});

}  // namespace
