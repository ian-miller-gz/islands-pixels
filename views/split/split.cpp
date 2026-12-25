// SPDX-License-Identifier: AGPL-3.0-or-later
#include "split.hpp"

#include "split.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SPLIT::Standing;

Standing standing, before;
SPLIT::Taker told;
Float given = 0.0f;

}  // namespace

auto PIXELS::VIEWS::SPLIT::state() -> const Standing & { return ::standing; }

auto PIXELS::VIEWS::SPLIT::taker() -> const Taker & { return ::told; }

void PIXELS::VIEWS::SPLIT::hold(const Taker &taker) { ::told = taker; }

void PIXELS::VIEWS::SPLIT::give(Float east) { ::given = east; }

void PIXELS::VIEWS::SPLIT::begin(const Standing &wanted) {
  ::standing = wanted;
}

void PIXELS::VIEWS::SPLIT::stand(const Standing &wanted) {
  ::standing = wanted;
  settle();
}

auto PIXELS::VIEWS::SPLIT::whole() -> ROOM::Box {
  return whole(ROOM::GET::window(), GET::top(), ::given);
}

auto PIXELS::VIEWS::SPLIT::shown(Whole region) -> Flag {
  if (region >= REGIONS) return false;
  if (::standing.alone != NONE) return region == ::standing.alone;
  return region == UPPER || (::standing.open && roomy(whole()));
}

auto PIXELS::VIEWS::SPLIT::parts() -> Parts {
  const ROOM::Box room = whole();
  const Float deep = GET::opened() ? held(room, ::standing.share) : 0.0f;
  return parted(room, deep);
}

auto PIXELS::VIEWS::SPLIT::box(Whole region) -> ROOM::Box {
  if (!shown(region)) return {};
  const Parts now = parts();
  return GET::opened() && region == LOWER ? now.lower : now.upper;
}

void PIXELS::VIEWS::SPLIT::open(Flag on) {
  if (on && (GET::opened() || !roomy(whole()))) return;
  stand({.open = on, .share = ::standing.share, .focus = on ? LOWER : UPPER});
}

void PIXELS::VIEWS::SPLIT::share(Float share) {
  const ROOM::Box room = whole();
  const Float deep = asked(room, share);
  if (deep <= 0.0f) return open(false);
  const Whole focus = GET::opened() ? ::standing.focus : LOWER;
  stand({.open = true, .share = deep / room.h, .focus = focus});
}

void PIXELS::VIEWS::SPLIT::widen() {
  if (::standing.alone != NONE) return stand(::before);
  if (!GET::opened()) return;
  ::before = ::standing;
  Standing wanted = ::standing;
  wanted.alone = wanted.focus;
  stand(wanted);
}

void PIXELS::VIEWS::SPLIT::focus(Whole region) {
  if (!shown(region)) return;
  Standing wanted = ::standing;
  wanted.focus = region;
  stand(wanted);
}

auto PIXELS::VIEWS::SPLIT::GET::opened() -> Flag {
  return shown(UPPER) && shown(LOWER);
}

auto PIXELS::VIEWS::SPLIT::GET::share() -> Float { return ::standing.share; }

auto PIXELS::VIEWS::SPLIT::GET::focus() -> Whole {
  if (shown(::standing.focus)) return ::standing.focus;
  return ::standing.focus == UPPER ? LOWER : UPPER;
}
