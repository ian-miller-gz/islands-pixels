// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "session.guard.internal.hpp"

auto PIXELS::SESSION::GUARD::standing() -> Standing & {
  static Standing standing;
  return standing;
}

auto PIXELS::SESSION::GUARD::found(Whole document) -> Guarded * {
  Vector<Guarded> &documents = standing().documents;
  const auto found = std::ranges::find(documents, document, &Guarded::document);
  return found == documents.end() ? nullptr : &*found;
}

auto PIXELS::SESSION::GUARD::begun(const Guarded &guarded) -> Held {
  const auto &[number, origin, picture, history] =
    DOCUMENTS::GET::document(guarded.document);
  return begun(guarded, picture, HISTORY::standing(history));
}

auto PIXELS::SESSION::GUARD::begun(
  const Guarded &guarded, const PICTURE::Picture &picture, Whole standing)
  -> Held {
  const DOCUMENTS::Origin &origin =
    DOCUMENTS::GET::document(guarded.document).origin;
  const auto writing = std::make_shared<Writing>();
  writing->folder = GET::folder();
  writing->head = {
    .number = origin.number,
    .name = origin.name,
    .path = origin.path,
    .size = picture.size,
    .bytes = guarded.file.size,
    .time = guarded.file.time,
    .standing = guarded.filed,
    .worked = guarded.worked};
  writing->picture = picture;
  writing->standing = standing;
  return writing;
}

void PIXELS::SESSION::GUARD::saved(
  Whole document, Whole standing, const DISK::Stand &stand) {
  Guarded *one = found(document);
  if (one == nullptr) return;
  const auto &history = DOCUMENTS::GET::document(document).history;
  const Flag newer = HISTORY::standing(history) != standing;
  Standing &all = GUARD::standing();
  for (Ending &ending : all.endings)
    if (ending.document == document) ending.waits = newer;
  if (one->writing)
    all.endings.push_back(
      {document, one->writing, JOURNAL::SAVED, false, newer,
       std::exchange(one->owed, {})});
  one->filed = standing;
  one->file = stand;
  one->worked = false;
  one->writing = newer ? begun(*one) : nullptr;
  one->since = DISK::GET::clock();
  one->state.answer = DISK::DONE;
  one->state.bytes = 0;
  one->state.guarded = !newer;
  if (!newer) one->state.written = one->state.synced = one->state.edits;
}

auto PIXELS::SESSION::GUARD::GET::own(Whole document) -> Own {
  const Guarded *one = found(document);
  return one == nullptr ? Own{} : Own{one->filed, one->file, one->worked};
}
