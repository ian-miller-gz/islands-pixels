// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <format>

#include "session.shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using SHELF::Entry;
using SHELF::Kept;
namespace FORMS = PALETTE::FILING;

constexpr STRING::Hot ENDING = ".gpl", GAP = " ", BETWEEN = "/";

void taken(Kept &kept, const String &file) {
  Vector<Byte> bytes;
  const DISK::Answer answer =
    DISK::read(SHELF::placed(kept, file), bytes, FORMS::LARGEST);
  if (answer != DISK::DONE) return;
  const String stem = std::filesystem::path(file).stem().string();
  FORMS::Read read = FORMS::read(bytes, stem);
  if (read.form != FORMS::NEITHER)
    kept.entries.push_back({file, std::move(read.palette)});
}

}  // namespace

void PIXELS::SESSION::SHELF::read(Kept &kept) {
  kept.read = true;
  kept.entries.clear();
  DISK::Stand stand;
  if (!kept.folder.empty() && DISK::stand(kept.folder, stand) == DISK::DONE)
    for (const String &file : DISK::list(kept.folder, ::ENDING))
      ::taken(kept, file);
  sort(kept);
}

auto PIXELS::SESSION::SHELF::placed(const Kept &kept, const String &file)
  -> String {
  return kept.folder + ::BETWEEN + file;
}

auto PIXELS::SESSION::SHELF::lay(
  const Kept &kept, const String &file, const String &text) -> DISK::Answer {
  if (const DISK::Answer refused = DISK::ready(kept.folder)) return refused;
  return DISK::replace(DISK::followed(placed(kept, file)), bytes(text), true);
}

auto PIXELS::SESSION::SHELF::fresh(
  const Kept &kept, const String &name, const String &own) -> String {
  const String wanted = FORMS::named(name);
  if (wanted == own) return own;
  Vector<String> files = DISK::list(kept.folder, {});
  std::ranges::transform(files, files.begin(), PALETTE::NAMES::folded);
  const String stem = wanted.substr(0, wanted.size() - String(::ENDING).size());
  String file = wanted;
  for (Whole number = 2;
       std::ranges::contains(files, PALETTE::NAMES::folded(file)); ++number)
    file = std::format("{}{}{}{}", stem, ::GAP, number, ::ENDING);
  return file;
}

void PIXELS::SESSION::SHELF::sort(Kept &kept) {
  std::ranges::stable_sort(
    kept.entries, PALETTE::NAMES::before,
    [](const Entry &one) { return one.palette.name; });
}

auto PIXELS::SESSION::SHELF::names(const Vector<Entry> &entries)
  -> Vector<String> {
  Vector<String> names;
  for (const Entry &entry : entries) names.push_back(entry.palette.name);
  return names;
}

auto PIXELS::SESSION::SHELF::bytes(const String &text) -> Vector<Byte> {
  return {text.begin(), text.end()};
}
