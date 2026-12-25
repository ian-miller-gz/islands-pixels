// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "recolour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using RECOLOUR::Act;
using RECOLOUR::Held;
namespace SWATCHES = PIXELS::PALETTE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SHARE = 64;
constexpr Whole SLICE = 1024;

auto changed(SWATCHES::Palette palette, const Act &act) -> SWATCHES::Palette {
  const Whole at =
    SWATCHES::found(palette, SWATCHES::colour(act.first), act.swatch);
  if (at != NONE) palette.swatches[at] = act.last;
  return palette;
}

void landed(const Held &act, TOOLS::RECOLOUR::Work &work) {
  PICTURE::Edit edit = TOOLS::RECOLOUR::done(work);
  RECOLOUR::times().landed = RECOLOUR::spent(act->until);
  RECOLOUR::forget(act);
  edit.before.palette = DOCUMENTS::GET::picture(act->document).palette;
  edit.after.palette = ::changed(edit.before.palette, *act);
  static_cast<void>(DOCUMENTS::apply(act->document, std::move(edit)));
}

}  // namespace

void PIXELS::VIEWS::RECOLOUR::land(const Held &act) {
  if (MAKING::GET::busy(act->document)) return;
  const auto found = act->found;
  const auto work =
    std::make_shared<TOOLS::RECOLOUR::Work>(TOOLS::RECOLOUR::begin(
      std::exchange(act->trial, {}), SWATCHES::colour(act->last),
      ::changed(found->picture.palette, *act)));
  act->stage = LANDING;
  static_cast<void>(MAKING::begin(
    act->document,
    {.large = found->wearers.size() > ::SHARE,
     .turn = [work] { return TOOLS::RECOLOUR::turn(*work, ::SLICE); },
     .land =
       [act, found, work] {
         if (act->found == found) ::landed(act, *work);
       },
     .drop =
       [act, found] {
         if (act->found == found) forget(act);
       }}));
}
