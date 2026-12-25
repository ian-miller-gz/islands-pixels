// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <numeric>
#include <utility>

#include "session.recover.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::RECOVER;

constexpr Integer DAY = 24 * 60 * 60;

auto newer(const Vector<Entry> &entries, Whole one, Whole other) -> Flag {
  if (entries[one].number != entries[other].number) return false;
  if (entries[one].time == entries[other].time) return one < other;
  return entries[one].time > entries[other].time;
}

}  // namespace

auto PIXELS::SESSION::RECOVER::waits(const Entry &entry) -> Flag {
  return entry.cause == JOURNAL::OPEN && entry.owed;
}

auto PIXELS::SESSION::RECOVER::gone(const Vector<Entry> &entries, Integer now)
  -> Vector<Whole> {
  const auto time = [&](Whole entry) {
    return std::min(entries[entry].time, now);
  };
  Vector<Whole> gone, kept(entries.size());
  std::iota(kept.begin(), kept.end(), Whole{0});
  std::erase_if(kept, [&](Whole entry) {
    return waits(entries[entry]) || entries[entry].health == JOURNAL::NEWER;
  });
  std::ranges::stable_sort(kept, std::ranges::greater(), time);
  Whole bytes = 0;
  for (const Whole entry : kept) {
    bytes += entries[entry].bytes;
    if (bytes > ROOM || now - time(entry) > DAYS * ::DAY) gone.push_back(entry);
  }
  return gone;
}

auto PIXELS::SESSION::RECOVER::named(const Vector<Entry> &entries)
  -> Vector<String> {
  Vector<String> paths(entries.size());
  for (Whole entry = 0; entry < entries.size(); ++entry) {
    const Entry &one = entries[entry];
    Flag last = one.borne != 0 && one.borne == one.number;
    for (Whole other = 0; other < entries.size(); ++other)
      last = last && !::newer(entries, other, entry);
    if (last) paths[entry] = one.path;
  }
  return paths;
}

void PIXELS::SESSION::RECOVER::rank(Vector<Entry> &entries) {
  std::ranges::stable_sort(entries, {}, [](const Entry &one) {
    return std::pair(!waits(one), -one.time);
  });
}
