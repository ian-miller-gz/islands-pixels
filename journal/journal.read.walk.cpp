// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "journal.limits.hpp"
#include "journal.read.records.hpp"
#include "journal.taken.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::JOURNAL;
using HISTORY::Entry;
using HISTORY::History;

auto placed(const History &history, Whole standing) -> Whole {
  const auto found =
    std::ranges::lower_bound(history.entries, standing, {}, &Entry::number);
  if (found != history.entries.end() && found->number == standing)
    return Whole(found - history.entries.begin()) + 1;
  return standing == history.base ? 0 : NONE;
}

}  // namespace

auto PIXELS::JOURNAL::RECORD::walked(Reading &reading, BYTES::Body &body)
  -> Flag {
  History &history = reading.read.history;
  static_cast<void>(BYTES::integer(body, LIMIT::TIME));
  const Whole standing = BYTES::whole(body, 0, LIMIT::NUMBER);
  const Whole aimed = BYTES::whole(body, 0, LIMIT::NUMBER);
  const Whole place = ::placed(history, standing);
  if (!BYTES::spent(body) || place == NONE) return false;
  auto &picture = reading.read.picture;
  const Whole next = picture.next;
  if (place > 0)
    picture = history.entries[place - 1].edit.after;
  else if (!history.entries.empty())
    picture = history.entries.front().edit.before;
  PARTS::aim(picture, aimed);
  picture.next = std::max(picture.next, next);
  history.done = place;
  ++history.count;
  return true;
}
