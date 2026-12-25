// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../session.hpp"
#include "views.foot.hpp"
#include "views.lift.internal.hpp"
#include "views.piece.hpp"
#include "views.surface.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LIFT::held;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace MOVE = TOOLS::MOVE;

constexpr STRING::Hot UNDRAWN = "note.undrawn";

auto allowed(Whole document, const Picture &picture) -> Flag {
  if (!DOCUMENTS::free(document)) return false;
  if (
    picture.piece || picture.selection ||
    PICTURE::layer(picture, picture.aimed).tiles.table)
    return true;
  FOOT::note(FOOT::TOLD, ::UNDRAWN);
  return false;
}

}  // namespace

auto PIXELS::VIEWS::LIFT::held() -> Held & {
  static Held one;
  return one;
}

auto PIXELS::VIEWS::LIFT::open(Whole document, const MOVE::Lift &lift)
  -> Answer {
  if (!DOCUMENTS::GET::stands(document)) return REFUSED;
  if (held().document != 0 || !PIECE::GET::idle(document)) return WAIT;
  const Picture &picture = DOCUMENTS::GET::picture(document);
  const Flag outline = lift.outline && !picture.piece;
  if (outline ? !picture.selection : !::allowed(document, picture))
    return REFUSED;
  Held &now = held();
  now = {.document = document, .lift = lift, .before = picture};
  now.lift.outline = outline;
  now.shown = picture;
  now.first = !picture.piece && picture.selection ? MOVE::outline(picture)
                                                  : MOVE::first(picture);
  if (!picture.piece) now.first.cover = lift.cover;
  now.lying = now.first;
  static_cast<void>(SURFACE::show(document, NAME, picture, LIVE));
  LIFT::lift();
  return OPEN;
}

void PIXELS::VIEWS::LIFT::show(const Piece &piece) {
  held().stale = held().stale || !MOVE::alike(held().lying, piece);
  held().lying = piece;
}

void PIXELS::VIEWS::LIFT::land() { held().landing = held().document != 0; }

auto PIXELS::VIEWS::LIFT::drop() -> Flag {
  const Held last = std::exchange(held(), {});
  if (last.document == 0) return false;
  halt(last);
  SURFACE::back(last.document, NAME);
  return true;
}

void PIXELS::VIEWS::LIFT::act(
  Whole document, const MOVE::Lift &lift, const Change &change) {
  const Piece first = MOVE::first(DOCUMENTS::GET::picture(document));
  if (MOVE::alike(change(first), first) || open(document, lift) != OPEN) return;
  show(change(GET::first()));
  land();
}

auto PIXELS::VIEWS::LIFT::GET::standing() -> Flag {
  return held().document != 0;
}

auto PIXELS::VIEWS::LIFT::GET::first() -> const Piece & { return held().first; }

auto PIXELS::VIEWS::LIFT::GET::piece() -> const Piece & { return held().lying; }
