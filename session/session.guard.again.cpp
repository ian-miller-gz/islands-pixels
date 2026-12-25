// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "session.guard.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::GUARD;

void released(Whole document) {
  for (Ending &ending : standing().endings)
    if (ending.document == document) ending.waits = false;
}

void refused(Guarded &one) {
  const Held writing = std::exchange(one.writing, nullptr);
  ++one.state.failed;
  one.state.answer = writing->answer;
  one.owed.clear();
  one.since = writing->since;
  one.after = DISK::GET::clock() + AGAIN;
  standing().endings.push_back(
    {one.document, writing, JOURNAL::OPEN, true, writing->synced, {}});
}

void landed(Whole document, const Held &writing) {
  Guarded *one = found(document);
  if (one == nullptr || one->writing != writing) return;
  State &state = one->state;
  state.bytes = writing->bytes;
  state.written = std::max(state.written, writing->written);
  if (!writing->whole) return ::refused(*one);
  state.answer = DISK::DONE;
  state.synced = writing->edits;
  state.guarded = state.synced == state.edits;
  state.longest = std::max(state.longest, writing->until - writing->since);
  ::released(document);
}

void handed(WORK::Job job) {
  WORK::ask(standing().desk, std::move(job));
  WORK::turn(standing().desk);
}

void handed(Guarded &one) {
  if (!one.writing) one.writing = begun(one);
  const Held writing = one.writing;
  writing->acts = std::exchange(one.owed, {});
  writing->edits = one.state.edits;
  writing->since = one.since;
  writing->whole = false;
  one.after = DISK::GET::clock() + PERIOD;
  ::handed(
    {[writing] { return written(*writing); },
     [writing, document = one.document] { ::landed(document, writing); },
     {}});
}

void handed(Ending ending) {
  const auto held = std::make_shared<Ending>(std::move(ending));
  Writing &writing = *held->writing;
  writing.acts = std::exchange(held->owed, {});
  writing.whole = writing.whole && writing.acts.empty();
  ::handed(
    {[held] { return ended(*held); },
     [held] {
       if (held->writing->whole) ::released(held->document);
     },
     {}});
}

auto due(const Guarded &one) -> Flag {
  if (DISK::GET::clock() < one.after || one.state.guarded) return false;
  if (one.state.answer != DISK::DONE) return true;
  return one.writing && (!one.owed.empty() || one.writing->file.empty());
}

}  // namespace

auto PIXELS::SESSION::GUARD::asked() -> Flag {
  Standing &all = standing();
  if (WORK::GET::busy(all.desk)) return false;
  Vector<Guarded *> waiting;
  for (Guarded &one : all.documents)
    if (::due(one)) waiting.push_back(&one);
  if (!waiting.empty()) {
    ::handed(**std::ranges::min_element(waiting, {}, &Guarded::after));
    return true;
  }
  const auto ending = std::ranges::find(all.endings, false, &Ending::waits);
  if (ending == all.endings.end()) return false;
  Ending taken = std::move(*ending);
  all.endings.erase(ending);
  ::handed(std::move(taken));
  return true;
}
