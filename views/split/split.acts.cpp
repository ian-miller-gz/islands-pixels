// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.hearing.hpp"
#include "split.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Act;
using SPLIT::LOWER;
using SPLIT::UPPER;
namespace NATIVE = INPUT::KEYS;

constexpr STRING::Hot AREA = "Views";
constexpr Whole PANEL = 'J', CYCLE = 6, TAKE = 8;

template <void (*ACT)()>
auto acted() -> Flag {
  ACT();
  return true;
}

void toggled() { SPLIT::open(!SPLIT::GET::opened()); }

void crossed() { SPLIT::focus(SPLIT::GET::focus() == UPPER ? LOWER : UPPER); }

auto row(STRING::Hot act, const KEYS::Chord &chord) -> KEYS::Row {
  return {.area = ::AREA, .act = act, .chord = chord};
}

const Act ACTS[] = {
  {::row("Second view", {.code = ::PANEL, .control = true}),
   ::acted<::toggled>},
  {::row("Full view", {.code = ::PANEL, .control = true, .shift = true}),
   ::acted<SPLIT::widen>},
  {::row("Other view", {.action = NATIVE::HOTKEY, .code = ::CYCLE}),
   ::acted<::crossed>},
  {::row("Divider", {.action = NATIVE::HOTKEY, .code = ::TAKE}),
   ::acted<SPLIT::grip>}};

const Flag filed = std::ranges::all_of(
  ::ACTS, [](const Act &act) { return HEARING::offer(act); });

}  // namespace
