// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "split/split.hpp"
#include "views.frame.hpp"
#include "views.press.internal.hpp"
#include "views.regions.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PRESS::held;
using PRESS::Pull;

constexpr Whole ROUTED = 100;

struct Feed {
  Vector<VIEWPORT::Point> places;
  Whole next = 0;
  Flag shift = false;
};
Feed feed;

void opened() {
  const Whole region = SPLIT::GET::focus();
  const VIEWPORT::Point from = ::feed.places.front();
  PRESS::begin(
    {.region = region,
     .document = REGIONS::GET::document(region),
     .from = from,
     .to = from,
     .opened = true,
     .standing = true,
     .shift = ::feed.shift});
  held().fed = held().stands;
}

void followed() {
  Pull &pull = held().pull;
  pull.opened = false;
  pull.closed = ::feed.next == ::feed.places.size();
  pull.standing = !pull.closed;
  if (pull.closed) return;
  pull.to = ::feed.places[::feed.next];
  pull.dragged =
    pull.dragged || VIEWPORT::cell(pull.to) != VIEWPORT::cell(pull.from);
}

void turned() {
  if (::feed.places.empty()) return;
  if (::feed.next == 0)
    ::opened();
  else if (held().fed)
    ::followed();
  if (!held().fed) return void(::feed = {});
  if (!PRESS::kept(held().pull)) return static_cast<void>(PRESS::drop());
  ++::feed.next;
  PRESS::turn(held().pull);
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = "press.feed", .stage = TURN, .rank = ::ROUTED, .turn = ::turned});

}  // namespace

auto PIXELS::VIEWS::PRESS::feed(
  const Vector<VIEWPORT::Point> &places, Flag shift) -> Flag {
  if (held().stands || !::feed.places.empty() || places.empty()) return false;
  if (!GET::shown(SPLIT::GET::focus())) return false;
  ::feed = {places, 0, shift};
  return true;
}
