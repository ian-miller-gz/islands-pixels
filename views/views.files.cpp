// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.files.hpp"

#include <filesystem>

#include "views.foot.hpp"

namespace {
using std::filesystem::path;
using namespace PIXELS::SESSION;

constexpr STRING::Hot WHYS[] = {
  "",
  "",
  "",
  "note.absent",
  "note.unread",
  "note.unwritable",
  "note.room",
  "note.broken",
  "note.imageless",
  "note.damaged",
  "note.newer",
  "note.over",
  ""};
static_assert(std::size(WHYS) == FILE::HALTED + 1);

constexpr STRING::Hot NOWHERE = "note.folder";

}  // namespace

void PIXELS::VIEWS::FILES::refused(const FILE::Landed &landed) {
  const Flag folder =
    landed.answer == FILE::ABSENT && landed.kind != FILE::OPENED;
  const STRING::Hot why = folder ? ::NOWHERE : ::WHYS[landed.answer];
  if (*why != '\0') FOOT::note(FOOT::TOLD, why);
}

auto PIXELS::VIEWS::FILES::named(const String &path) -> String {
  return ::path(path).filename().string();
}
