// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "recolour.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using COLOUR::Subject;
using RECOLOUR::acts;
using RECOLOUR::Held;
using RECOLOUR::raised;
namespace SWATCHES = PIXELS::PALETTE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

void opened(const Subject &subject) {
  if (subject.kind == COLOUR::SWATCH) {
    const SWATCHES::Swatch first =
      COLOUR::GET::worn(subject.document).swatches[subject.swatch];
    acts().push_back(
      std::make_shared<RECOLOUR::Act>(RECOLOUR::Act{
        .document = subject.document,
        .swatch = subject.swatch,
        .first = first,
        .last = first,
        .since = RECOLOUR::now()}));
  }
  RECOLOUR::row();
}

void turned(const Subject &, SWATCHES::Colour colour) {
  if (const Held act = raised()) act->last = SWATCHES::swatch(colour);
}

auto kept(const Subject &, const SWATCHES::Swatch &swatch) -> Flag {
  const Held act = raised();
  if (!act) return false;
  act->last = swatch;
  if (!RECOLOUR::wears(*act)) return RECOLOUR::forget(act), false;
  act->closing = true;
  act->until = RECOLOUR::now();
  if (act->stage == RECOLOUR::FOUND) RECOLOUR::land(act);
  return true;
}

void dropped(const Subject &) {
  if (const Held act = raised()) RECOLOUR::forget(act);
}

void wearing(Whole document, SWATCHES::Palette &palette) {
  for (const Held &act : acts()) {
    if (act->document != document || !act->closing) continue;
    const Whole at =
      SWATCHES::found(palette, SWATCHES::colour(act->first), act->swatch);
    if (at != NONE) palette.swatches[at] = act->last;
  }
}

void told(const DOCUMENTS::Told &told) {
  if (told.edit.kind == PICTURE::SWATCHED) return;
  for (const Held &act : acts())
    if (act->document == told.document) RECOLOUR::again(*act);
}

void closed(Whole document) {
  for (const Held &act : Vector<Held>(acts()))
    if (act->document == document) RECOLOUR::forget(act);
}

const Flag filed =
  COLOUR::offer(
    COLOUR::Rider{
      .name = RECOLOUR::NAME,
      .opened = ::opened,
      .turned = ::turned,
      .kept = ::kept,
      .dropped = ::dropped,
      .wearing = ::wearing}) &&
  DOCUMENTS::offer(
    {.name = RECOLOUR::NAME, .told = ::told, .closed = ::closed});

}  // namespace

auto PIXELS::VIEWS::RECOLOUR::acts() -> Vector<Held> & {
  static Vector<Held> rows;
  return rows;
}

auto PIXELS::VIEWS::RECOLOUR::raised() -> Held {
  if (acts().empty() || acts().back()->closing) return nullptr;
  return acts().back();
}
