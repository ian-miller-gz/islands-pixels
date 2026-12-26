// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "../palette.hpp"
#include "session.file.internal.hpp"
#include "session.places.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::FILING;
using Path = std::filesystem::path;

constexpr STRING::Hot FIRST = "/Pictures/Islands";
constexpr STRING::Hot TAKEN[] = {ENDING, PNG, ".bmp", ".tga", ".jpg", ".jpeg"};

constexpr Answer ANSWERS[] = {DONE, ABSENT, UNREADABLE, UNWRITABLE,
                              FULL, LARGE,  BROKEN,     BROKEN};
static_assert(std::size(ANSWERS) == DISK::BROKEN + 1);

}  // namespace

auto PIXELS::SESSION::FILING::answered(DISK::Answer answer) -> Answer {
  return ::ANSWERS[answer];
}

auto PIXELS::SESSION::FILING::beside(const String &path) -> DISK::Beside {
  const String first = GET::folder();
  if (!first.empty() && Path(path).parent_path() == Path(first))
    if (const DISK::Answer made = DISK::ready(first); made != DISK::DONE)
      return {.path = path, .answer = made};
  return DISK::begin(path);
}

auto PIXELS::SESSION::FILING::ended(const String &path, STRING::Hot ending)
  -> String {
  const String own = Path(path).extension().string();
  const String folded = PALETTE::NAMES::folded(own);
  if (folded == ending) return path;
  const Flag taken = std::ranges::any_of(
    ::TAKEN, [&](STRING::Hot one) { return folded == one; });
  return path.substr(0, path.size() - (taken ? own.size() : 0)) + ending;
}

auto PIXELS::SESSION::FILING::GET::name(Whole document) -> String {
  const String &name = DOCUMENTS::GET::document(document).origin.name;
  if (!name.empty()) return name;
  const Known *one = known(document);
  return one == nullptr ? String() : one->title;
}

auto PIXELS::SESSION::FILING::GET::path(Whole document) -> String {
  return DOCUMENTS::GET::document(document).origin.path;
}

auto PIXELS::SESSION::FILING::GET::image(Whole document) -> String {
  const Known *one = known(document);
  return one == nullptr ? String() : one->image;
}

auto PIXELS::SESSION::FILING::GET::folder() -> String {
  const String home = PLACES::GET::home();
  return home.empty() ? home : home + ::FIRST;
}
