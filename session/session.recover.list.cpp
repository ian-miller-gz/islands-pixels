// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <optional>
#include <utility>

#include "session.recover.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::RECOVER;

constexpr Integer SECOND = 1;

auto bare(const GUARD::Found &found, JOURNAL::Health health) -> Entry {
  return {
    .file = found.file,
    .number = found.number,
    .time = found.began,
    .cause = found.cause,
    .health = health};
}

auto entered(const GUARD::Found &found, const Vector<Byte> &bytes) -> Entry {
  JOURNAL::Head head;
  const JOURNAL::Health front = JOURNAL::head(bytes, head);
  const JOURNAL::Last last = JOURNAL::last(bytes);
  if (front != JOURNAL::WHOLE) return ::bare(found, front);
  if (last.health == JOURNAL::DAMAGED && last.time < ::SECOND)
    return ::bare(found, JOURNAL::DAMAGED);
  Entry entry = ::bare(found, JOURNAL::WHOLE);
  entry.name = std::move(head.name);
  entry.path = std::move(head.path);
  entry.size = head.size;
  entry.edits = last.edits;
  entry.time = last.time;
  entry.owed = head.worked || last.standing != head.standing;
  return entry;
}

auto seen(const Looking &looking, const GUARD::Found &found)
  -> std::optional<Entry> {
  const String place = looking.folder + "/" + found.file;
  DISK::Stand stand;
  if (DISK::held(place)) return {};
  if (DISK::stand(place, stand) != DISK::DONE) return {};
  const auto known = std::ranges::find(looking.known, found.file, &Entry::file);
  Entry entry;
  if (known != looking.known.end() && known->bytes == stand.size) {
    entry = *known;
  } else {
    Vector<Byte> bytes;
    if (DISK::read(place, bytes, JOURNAL::LARGEST) != DISK::DONE) return {};
    entry = ::entered(found, bytes);
    entry.bytes = bytes.size();
  }
  entry.borne = borne(entry.path);
  return entry;
}

void erased(Looking &looking) {
  for (const Whole entry : gone(looking.entries, DISK::GET::now())) {
    const String place = looking.folder + "/" + looking.entries[entry].file;
    if (!DISK::held(place)) static_cast<void>(DISK::remove(place));
    looking.entries[entry].health = JOURNAL::DAMAGED;
  }
}

}  // namespace

auto PIXELS::SESSION::RECOVER::turn(Looking &looking) -> Flag {
  if (!std::exchange(looking.begun, true)) looking.found = GUARD::list();
  if (looking.at < looking.found.size()) {
    if (auto entry = ::seen(looking, looking.found[looking.at++]))
      looking.entries.push_back(std::move(*entry));
    return false;
  }
  if (looking.first) ::erased(looking);
  std::erase_if(looking.entries, [](const Entry &one) {
    const Flag idle = one.cause == JOURNAL::OPEN && !one.owed;
    return one.health == JOURNAL::DAMAGED ||
           (idle && one.health != JOURNAL::NEWER);
  });
  rank(looking.entries);
  return true;
}

auto PIXELS::SESSION::RECOVER::borne(const String &path) -> Whole {
  Vector<Byte> bytes;
  JOURNAL::Head head;
  if (path.empty()) return 0;
  if (DISK::head(path, bytes, JOURNAL::FRONT) != DISK::DONE) return 0;
  const Flag own =
    JOURNAL::kept(bytes) && JOURNAL::head(bytes, head) == JOURNAL::WHOLE;
  return own ? head.number : 0;
}
