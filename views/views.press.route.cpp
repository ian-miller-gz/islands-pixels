// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/nga.hpp>
#include <island/gui/stroke.hpp>

#include "split/split.hpp"
#include "views.frame.hpp"
#include "views.press.internal.hpp"
#include "views.regions.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GUI::SAC::STROKE::Gesture;
using PRESS::held;
using PRESS::Pull;
using PRESS::Taker;

constexpr Whole ROUTED = 100;

auto seen(Whole region) -> Gesture {
  return GUI::SAC::STROKE::GET::gesture(SPLIT::GET::page(region));
}

void ended() {
  held().pull.standing = false;
  held().pull.closed = true;
  PRESS::turn(held().pull);
}

void opened(Whole region, const Gesture &gesture) {
  Pull pull{.region = region, .document = REGIONS::GET::document(region)};
  pull.from = pull.to = PRESS::placed(region, gesture.from.at);
  pull.control = gesture.control;
  pull.shift = gesture.shift;
  pull.alt = gesture.alt;
  PRESS::begin(pull);
}

void followed() {
  Pull &pull = held().pull;
  const Gesture now = ::seen(pull.region);
  if (!PRESS::kept(pull) || !(now.standing || now.closed))
    return static_cast<void>(PRESS::drop());
  pull.to = PRESS::placed(pull.region, now.to.at);
  pull.opened = now.opened;
  pull.standing = now.standing;
  pull.closed = now.closed;
  pull.dragged = now.dragged;
  PRESS::turn(pull);
}

void asked(Whole region) {
  const auto ask = GUI::NGA::GET::asked(SPLIT::GET::page(region));
  if (!ask.asked || ask.board != PRESS::BOARD) return;
  Pull pull{.region = region, .document = REGIONS::GET::document(region)};
  pull.from = pull.to = VIEWPORTS::GET::at(region, ask.x, ask.y);
  static_cast<void>(
    std::ranges::any_of(PRESS::takers(), [&](const Taker &taker) {
      return taker.asked != nullptr && taker.asked(pull);
    }));
}

void routed() {
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    if (!PRESS::GET::shown(region)) continue;
    const Flag under = SPLIT::GET::under() == region;
    if (under) ::asked(region);
    const Gesture now = ::seen(region);
    if (now.opened && held().stands) ::ended();
    if (now.opened && under) ::opened(region, now);
  }
  if (held().stands && !held().fed) ::followed();
}

const Flag filed = VIEWS::offer(
  Turn{.name = "press", .stage = TURN, .rank = ::ROUTED, .turn = ::routed});

}  // namespace
