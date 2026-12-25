// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>

#include "../session.hpp"
#include "split/split.hpp"
#include "views.cells.hpp"
#include "views.frame.hpp"
#include "views.outline.tip.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using OUTLINE::TIP::Drawn;

constexpr STRING::Hot HOME = "outline", INK = "outline.ink";
constexpr Whole SEATED = 955;

struct Kept {
  GUI::Handle page = GUI::NONE;
  Whole generation = 0;
  Drawn drawn;
};
std::array<Kept, SPLIT::REGIONS> kept;

auto alike(const Drawn &one, const Drawn &other) -> Flag {
  return one.step == other.step && one.tip.size == other.tip.size &&
         one.tip.round == other.tip.round && one.tip.inked == other.tip.inked;
}

void drawn(Whole region) {
  const GUI::Handle page = SPLIT::GET::page(region);
  auto &[home, generation, last] = ::kept[region];
  if (page == GUI::NONE) return void(::kept[region] = {});
  Drawn now = OUTLINE::TIP::wanted(region);
  const Flag same = page == home && generation == GUI::GET::generation(page);
  if (!same || now.shown != last.shown)
    GUI::set(page, ::HOME, GUI::Visibility{now.shown});
  if (!now.shown) return void(last.shown = false);
  now.dark = last.dark;
  now.light = last.light;
  if (!same || !::alike(now, last)) OUTLINE::TIP::hang(region, now, !same);
  if (!same || now.step != last.step || now.at != last.at)
    OUTLINE::TIP::move(page, now);
  if (now.tip.inked)
    GUI::set(page, ::INK, CELLS::coloured(SESSION::COLOURS::GET::first()));
  ::kept[region] = {page, GUI::GET::generation(page), now};
}

void turned() {
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) ::drawn(region);
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::HOME, .stage = TURN, .rank = ::SEATED, .turn = ::turned});

}  // namespace

auto PIXELS::VIEWS::OUTLINE::TIP::GET::drawn(Whole region) -> const Drawn & {
  return ::kept[region].drawn;
}
