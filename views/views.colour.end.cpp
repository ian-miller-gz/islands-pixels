// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "views.colour.internal.hpp"
#include "views.palette.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using COLOUR::Rider;
using COLOUR::riders;
using COLOUR::state;
using COLOUR::Subject;

void landed(const Subject &subject, const PIXELS::PALETTE::Palette &after) {
  const PIXELS::PALETTE::Swatch &swatch = after.swatches[subject.swatch];
  const Flag had = std::ranges::any_of(riders(), [&](const Rider &rider) {
    return rider.kept != nullptr && rider.kept(subject, swatch);
  });
  if (!had) static_cast<void>(VIEWS::PALETTE::take(subject.document, after));
}

}  // namespace

void PIXELS::VIEWS::COLOUR::end(Flag kept) {
  if (!state().stands) return;
  const Subject subject = state().subject;
  const Flag swatched = subject.kind == SWATCH;
  if (!swatched && !kept) back(GET::first());
  const Flag lands = swatched && kept && GET::differs() && GET::whole();
  const PIXELS::PALETTE::Palette after = GET::worn(subject.document);
  state().stands = false;
  if (lands) return ::landed(subject, after);
  for (const Rider &rider : riders())
    if (rider.dropped != nullptr) rider.dropped(subject);
}

void PIXELS::VIEWS::COLOUR::tell() {
  const PIXELS::PALETTE::Colour colour = GET::trial();
  if (!state().stands || colour == std::exchange(state().told, colour)) return;
  state().frames.shown = TEXTURE::GET::frame();
  for (const Rider &rider : riders())
    if (rider.turned != nullptr) rider.turned(state().subject, colour);
}
