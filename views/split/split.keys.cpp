// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "../views.hearing.hpp"
#include "split.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using KEYS::Chord;
namespace NATIVE = INPUT::KEYS;

constexpr Float STEP = 8.0f, LARGE = 80.0f;

Flag taken = false;
SPLIT::Standing from;

struct Held {
  Chord chord;
  void (*act)(Float by) = nullptr;
  Float by = 0.0f;
};

void moved(Float by) {
  const ROOM::Box room = SPLIT::whole();
  if (!SPLIT::roomy(room)) return;
  const Float deep = SPLIT::parts().lower.h + by;
  SPLIT::share(std::max(deep, SPLIT::SHALLOW) / room.h);
}

void most(Float) { SPLIT::share(1.0f); }

void least(Float) { ::moved(-SPLIT::whole().h); }

void toggled(Float) { SPLIT::open(!SPLIT::GET::opened()); }

void dropped(Float) {
  SPLIT::loosen();
  SPLIT::stand(::from);
}

void released(Float) { SPLIT::loosen(); }

const Held HELD[] = {
  {{.action = NATIVE::UP}, ::moved, ::STEP},
  {{.action = NATIVE::UP, .shift = true}, ::moved, ::LARGE},
  {{.action = NATIVE::DOWN}, ::moved, -::STEP},
  {{.action = NATIVE::DOWN, .shift = true}, ::moved, -::LARGE},
  {{.action = NATIVE::HOME}, ::most},
  {{.action = NATIVE::END}, ::least},
  {{.action = NATIVE::ENTER}, ::toggled},
  {{.code = NATIVE::ESCAPE}, ::dropped},
  {{.code = NATIVE::TAB}, ::released}};

auto heard(const Chord &struck, Flag) -> HEARING::Answer {
  if (!::taken) return HEARING::PASSED;
  const auto at = std::ranges::find(::HELD, struck, &Held::chord);
  if (at == std::end(::HELD)) return HEARING::PASSED;
  at->act(at->by);
  return HEARING::TAKEN;
}

const Flag filed = HEARING::offer(
  HEARING::Gate{
    .name = SPLIT::NAME, .rank = HEARING::REGIONS, .hear = ::heard});

}  // namespace

auto PIXELS::VIEWS::SPLIT::gripped() -> Flag { return ::taken; }

void PIXELS::VIEWS::SPLIT::grip() {
  if (!::taken) ::from = state();
  ::taken = true;
}

void PIXELS::VIEWS::SPLIT::loosen() { ::taken = false; }
