// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "session.shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using SHELF::Entry;
using SHELF::Kept;
using SHELF::Told;
namespace FORMS = PALETTE::FILING;
namespace NAMES = PALETTE::NAMES;

auto renamed(const Kept &kept, const Entry &entry, const String &name)
  -> String {
  Vector<Byte> bytes;
  const String path = SHELF::placed(kept, entry.file);
  if (
    DISK::read(path, bytes, FORMS::LARGEST) == DISK::DONE &&
    FORMS::form(bytes) == FORMS::GPL)
    return PALETTE::GPL::renamed({bytes.begin(), bytes.end()}, name);
  PALETTE::Palette palette = entry.palette;
  palette.name = name;
  return FORMS::written(palette, FORMS::GPL);
}

auto gone(const Kept &kept, const String &file) -> DISK::Answer {
  const DISK::Answer answer = DISK::remove(SHELF::placed(kept, file));
  return answer == DISK::ABSENT ? DISK::DONE : answer;
}

}  // namespace

auto PIXELS::SESSION::SHELF::rename(
  Kept &kept, const String &file, const String &name) -> Told {
  const auto at = std::ranges::find(kept.entries, file, &Entry::file);
  const String typed = NAMES::typed(name);
  if (at == kept.entries.end() || typed.empty()) return {.answer = SAME};
  if (at->palette.name == typed) return {.answer = SAME};
  Entry entry = *at;
  entry.palette.name = NAMES::free(names(kept.entries), typed);
  entry.file = fresh(kept, entry.palette.name, file);
  const String text = ::renamed(kept, *at, entry.palette.name);
  if (const DISK::Answer refused = lay(kept, entry.file, text))
    return {.answer = FAILED, .disk = refused};
  if (entry.file == file || ::gone(kept, file) == DISK::DONE)
    kept.entries.erase(at);
  kept.entries.push_back(entry);
  sort(kept);
  return {.palette = entry.palette};
}

auto PIXELS::SESSION::SHELF::remove(Kept &kept, const String &file) -> Told {
  const auto at = std::ranges::find(kept.entries, file, &Entry::file);
  if (at == kept.entries.end()) return {.answer = SAME};
  if (const DISK::Answer refused = ::gone(kept, file))
    return {.answer = FAILED, .disk = refused};
  kept.entries.erase(at);
  return {};
}
