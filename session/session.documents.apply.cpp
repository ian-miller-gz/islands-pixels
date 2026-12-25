// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "session.documents.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::DOCUMENTS;
using PICTURE::Edit;
using PICTURE::Picture;

void painted(Edit &edit, const Picture &standing) {
  if (edit.before.palette != edit.after.palette) return;
  edit.before.palette = edit.after.palette = standing.palette;
}

auto waits(const Edit &edit, const Picture &standing) -> Flag {
  return standing.piece && edit.kind != PICTURE::PIECED &&
         edit.kind != PICTURE::SWATCHED;
}

void settled(Edit &edit, const Picture &standing) {
  edit.before = standing;
  if (edit.kind != PICTURE::STACKED) edit.after.aimed = standing.aimed;
  if (PICTURE::place(edit.after, edit.after.aimed) == NONE)
    edit.after.aimed = edit.after.layers.back().number;
  edit.after.next = std::max(edit.after.next, standing.next);
}

using Walk = auto (*)(HISTORY::History &, Picture &) -> const HISTORY::Entry *;

auto walked(Whole document, Way way, Walk walk) -> Flag {
  Document *held = SESSION::DOCUMENTS::held(document);
  if (held == nullptr) return false;
  const Picture before = held->picture;
  const HISTORY::Entry *entry = walk(held->history, held->picture);
  if (entry == nullptr) return false;
  const auto touched = PICTURE::touched(before, held->picture);
  tell(hearers(), &Hearer::told, Told{document, way, entry->edit, touched});
  return true;
}

}  // namespace

auto PIXELS::SESSION::DOCUMENTS::apply(Whole document, Edit edit) -> Answer {
  Document *held = SESSION::DOCUMENTS::held(document);
  if (held == nullptr) return STALE;
  if (PICTURE::none(edit)) return SAME;
  ::painted(edit, held->picture);
  if (!PICTURE::none({edit.kind, held->picture, edit.before})) return STALE;
  if (::waits(edit, held->picture)) return WAIT;
  ::settled(edit, held->picture);
  const auto touched = PICTURE::touched(edit.before, edit.after);
  held->picture = edit.after;
  HISTORY::add(held->history, std::move(edit));
  const Edit &laid = held->history.entries.back().edit;
  tell(hearers(), &Hearer::told, Told{document, DONE, laid, touched});
  return LAID;
}

auto PIXELS::SESSION::DOCUMENTS::undo(Whole document) -> Flag {
  return ::walked(document, UNDONE, HISTORY::undo);
}

auto PIXELS::SESSION::DOCUMENTS::redo(Whole document) -> Flag {
  return ::walked(document, REDONE, HISTORY::redo);
}

auto PIXELS::SESSION::DOCUMENTS::GET::stands(Whole document) -> Flag {
  return held(document) != nullptr;
}

auto PIXELS::SESSION::DOCUMENTS::GET::document(Whole document)
  -> const Document & {
  static const Document none{0, {}, PICTURE::create({}), {}};
  const Document *found = held(document);
  return found == nullptr ? none : *found;
}

auto PIXELS::SESSION::DOCUMENTS::GET::picture(Whole document)
  -> const Picture & {
  return GET::document(document).picture;
}
