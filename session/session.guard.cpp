// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "session.guard.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::GUARD;
using HISTORY::Entry;
using HISTORY::History;

auto first(const Guarded &one, const DOCUMENTS::Told &told) -> Held {
  const History &history = DOCUMENTS::GET::document(one.document).history;
  if (told.way == DOCUMENTS::UNDONE)
    return begun(one, told.edit.after, history.entries[history.done].number);
  const Whole before =
    history.done > 1 ? history.entries[history.done - 2].number : history.base;
  return begun(one, told.edit.before, before);
}

auto acted(const DOCUMENTS::Told &told) -> Act {
  const auto &[document, origin, picture, history] =
    DOCUMENTS::GET::document(told.document);
  const Integer now = DISK::GET::now();
  if (told.way == DOCUMENTS::DONE)
    return JOURNAL::Step{now, history.base, history.entries.back()};
  return JOURNAL::Walk{now, HISTORY::standing(history), picture};
}

void heard(const DOCUMENTS::Told &told) {
  Guarded *one = found(told.document);
  if (one == nullptr) return;
  ++one->state.edits;
  one->state.guarded = false;
  if (one->state.answer != DISK::DONE) return;
  if (one->owed.empty()) one->since = DISK::GET::clock();
  if (!one->writing) one->writing = ::first(*one, told);
  one->owed.push_back(::acted(told));
}

void taken(Guarded &one, const Held &writing) {
  one.filed = writing->head.standing;
  one.file = {writing->head.bytes, writing->head.time};
  one.worked = writing->head.worked;
  one.state.bytes = writing->bytes;
  one.state.guarded = writing->answer == DISK::DONE;
  if (one.state.guarded) return void(one.writing = writing);
  standing().endings.push_back(
    {one.document, writing, JOURNAL::OPEN, true, true, {}});
  one.writing = begun(one);
}

void opened(Whole document) {
  const auto &[number, origin, picture, history] =
    DOCUMENTS::GET::document(document);
  Guarded one{.document = document, .filed = HISTORY::standing(history)};
  one.worked = origin.worked;
  one.since = DISK::GET::clock();
  one.state.guarded = !one.worked;
  if (const Held writing = std::exchange(standing().arriving, nullptr))
    ::taken(one, writing);
  else if (one.worked)
    one.writing = begun(one);
  standing().documents.push_back(std::move(one));
}

void closed(Whole document) {
  Guarded *one = found(document);
  if (one == nullptr) return;
  const Flag refused = one->state.answer != DISK::DONE && !one->state.guarded;
  if (refused) one->writing = begun(*one);
  if (one->writing)
    standing().endings.push_back(
      {document, one->writing, one->cause, false, false, std::move(one->owed)});
  std::erase_if(standing().documents, [document](const Guarded &other) {
    return other.document == document;
  });
}

const Flag filed = DOCUMENTS::offer(
  {.name = "guard", .opened = ::opened, .told = ::heard, .closed = ::closed});

}  // namespace

void PIXELS::SESSION::GUARD::close(Whole document, JOURNAL::Cause cause) {
  if (Guarded *one = found(document)) one->cause = cause;
}

auto PIXELS::SESSION::GUARD::GET::state(Whole document) -> State {
  const Guarded *one = found(document);
  return one == nullptr ? State{} : one->state;
}
