// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "recolour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using RECOLOUR::Act;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SHARE = 64;
constexpr Whole LIVE = 25;
constexpr Whole SLICE = 64;

auto seen(Whole document, PICTURE::Size size) -> Vector<PICTURE::Window> {
  Vector<PICTURE::Window> seen;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    if (REGIONS::GET::document(region) == document)
      seen.push_back(VIEWPORT::whole(VIEWPORTS::GET::window(region), size));
  return seen;
}

void counted(Act &act) {
  act.trial = TOOLS::RECOLOUR::begin(act.found);
  act.stage = RECOLOUR::FOUND;
  RECOLOUR::times().found = RECOLOUR::spent(act.since);
}

}  // namespace

auto PIXELS::VIEWS::RECOLOUR::vain(const Act &act) -> Flag {
  return act.stage == FOUND && act.found->count.open == 0;
}

auto PIXELS::VIEWS::RECOLOUR::wears(const Act &act) -> Flag {
  return act.on && !vain(act) &&
         PIXELS::PALETTE::colour(act.first) !=
           PIXELS::PALETTE::colour(act.last);
}

void PIXELS::VIEWS::RECOLOUR::find(const Held &act) {
  const Whole document = act->document;
  if (!PIECE::GET::idle(document) || !DOCUMENTS::ready(document)) return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const auto found = std::make_shared<TOOLS::RECOLOUR::Found>(
    TOOLS::RECOLOUR::begin(picture, PIXELS::PALETTE::colour(act->first)));
  act->found = found;
  act->stage = READING;
  static_cast<void>(MAKING::begin(
    document,
    {.large = PICTURE::tiles(picture.size) * picture.layers.size() > ::SLICE,
     .turn = [found] { return TOOLS::RECOLOUR::turn(*found, ::SLICE); },
     .land =
       [act, found] {
         if (act->found == found) ::counted(*act);
       },
     .drop =
       [act, found] {
         if (act->found == found) forget(act);
       }}));
}

void PIXELS::VIEWS::RECOLOUR::show(Act &act) {
  if (!wears(act)) return SURFACE::back(act.document, NAME);
  static_cast<void>(TOOLS::RECOLOUR::turn(
    act.trial, PIXELS::PALETTE::colour(act.last),
    ::seen(act.document, act.trial.picture.size), ::SHARE));
  static_cast<void>(
    SURFACE::show(act.document, NAME, act.trial.picture, ::LIVE));
}

void PIXELS::VIEWS::RECOLOUR::again(Act &act) {
  const Stage stood = std::exchange(act.stage, OWED);
  if (stood == OWED) return;
  act.found = nullptr;
  act.trial = {};
  if (stood != FOUND) static_cast<void>(MAKING::halt(act.document));
  SURFACE::back(act.document, NAME);
}

void PIXELS::VIEWS::RECOLOUR::forget(const Held &act) {
  again(*act);
  std::erase(acts(), act);
}
