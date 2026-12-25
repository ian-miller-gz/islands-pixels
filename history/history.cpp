// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "history.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::HISTORY;

void trimmed(History &history) {
  Whole held = 0;
  for (const Entry &entry : history.entries) held += entry.bytes;
  auto kept = history.entries.begin();
  for (; held > ROOM && kept + 1 != history.entries.end(); ++kept) {
    held -= kept->bytes;
    history.base = kept->number;
  }
  history.entries.erase(history.entries.begin(), kept);
}

void walked(
  History &history, const Entry &entry, const PICTURE::Picture &to,
  PICTURE::Picture &picture) {
  const Whole aimed =
    entry.edit.kind == PICTURE::STACKED ? to.aimed : picture.aimed;
  const Whole next = std::max(picture.next, to.next);
  picture = to;
  picture.aimed = aimed;
  picture.next = next;
  ++history.count;
}

}  // namespace

void PIXELS::HISTORY::add(History &history, PICTURE::Edit edit) {
  history.entries.resize(history.done);
  const Whole bytes = weight(edit);
  history.entries.push_back({std::move(edit), history.next++, bytes});
  ::trimmed(history);
  history.done = history.entries.size();
  ++history.count;
}

auto PIXELS::HISTORY::undo(History &history, PICTURE::Picture &picture)
  -> const Entry * {
  if (!undoable(history)) return nullptr;
  const Entry &entry = history.entries[--history.done];
  ::walked(history, entry, entry.edit.before, picture);
  return &entry;
}

auto PIXELS::HISTORY::redo(History &history, PICTURE::Picture &picture)
  -> const Entry * {
  if (!redoable(history)) return nullptr;
  const Entry &entry = history.entries[history.done++];
  ::walked(history, entry, entry.edit.after, picture);
  return &entry;
}

auto PIXELS::HISTORY::undoable(const History &history) -> Flag {
  return history.done > 0;
}

auto PIXELS::HISTORY::redoable(const History &history) -> Flag {
  return history.done < history.entries.size();
}

auto PIXELS::HISTORY::standing(const History &history) -> Whole {
  return undoable(history) ? history.entries[history.done - 1].number
                           : history.base;
}
