// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../../disk.hpp"
#include "../../session.hpp"
#include "recolour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using RECOLOUR::acts;
using RECOLOUR::Held;

constexpr Whole SHOWN = 130;
constexpr Float PATIENCE = 0.25f;
constexpr STRING::Hot NOTE = "note.recolouring";

auto landing() -> Held {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  const auto at = std::ranges::find_if(acts(), [&](const Held &act) {
    return act->closing && act->document == front;
  });
  return at == acts().end() ? nullptr : *at;
}

void noted() {
  static Flag ours = false;
  const Held act = ::landing();
  const Flag late = act && RECOLOUR::spent(act->until).seconds > ::PATIENCE;
  if (late) FOOT::note(FOOT::WORKING, ::NOTE);
  if (std::exchange(ours, late) && !late) FOOT::lower(FOOT::WORKING);
}

void told() {
  const Held act = RECOLOUR::raised();
  RECOLOUR::Told now{
    .stands = act != nullptr,
    .working = std::ranges::any_of(
      acts(),
      [](const Held &one) {
        return one->closing || one->stage != RECOLOUR::FOUND;
      }),
    .found = RECOLOUR::times().found,
    .landed = RECOLOUR::times().landed};
  if (act) {
    now.on = act->on && !RECOLOUR::vain(*act);
    now.counted = act->stage == RECOLOUR::FOUND;
    if (now.counted) now.count = act->found->count;
  }
  RECOLOUR::tell(now);
}

void turned() {
  for (const Held &act : Vector<Held>(acts()))
    if (act->stage == RECOLOUR::OWED) RECOLOUR::find(act);
  RECOLOUR::row();
  for (const Held &act : Vector<Held>(acts()))
    if (act->stage == RECOLOUR::FOUND)
      act->closing ? RECOLOUR::land(act) : RECOLOUR::show(*act);
  ::noted();
  ::told();
}

auto escaped() -> Flag {
  const Held act = ::landing();
  if (act) RECOLOUR::forget(act);
  return act != nullptr;
}

const Flag filed = VIEWS::offer(
                     Turn{
                       .name = RECOLOUR::NAME,
                       .stage = TURN,
                       .rank = ::SHOWN,
                       .turn = ::turned}) &&
                   STEPS::offer(
                     STEPS::Step{
                       .name = RECOLOUR::NAME,
                       .rank = STEPS::ACT,
                       .escape = ::escaped,
                       .stands = [] { return ::landing() != nullptr; }});

}  // namespace
