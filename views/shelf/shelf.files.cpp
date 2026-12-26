// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../../text.hpp"
#include "shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace KEPT = SESSION::SHELF;

constexpr STRING::Hot OVER = "shelf.over", CANCEL = "shelf.cancel";

struct Asked {
  String path;
  PIXELS::PALETTE::Palette palette;
};
Asked asked;
String folder;

auto begun() -> const String & {
  if (::folder.empty()) ::folder = SESSION::PLACES::GET::home();
  return ::folder;
}

void visited(const String &path) {
  ::folder = std::filesystem::path(path).parent_path().string();
}

void counted(const KEPT::Told &told) {
  if (told.answer == KEPT::FAILED || told.answer == KEPT::ALIEN)
    return SHELF::told(told);
  if (told.left > 0)
    return FOOT::note(FOOT::TOLD, "note.left", {std::to_string(told.left)});
  if (told.passed > 0)
    return FOOT::note(FOOT::TOLD, "note.passed", {std::to_string(told.passed)});
  if (!KEPT::GET::kept()) return;
  SHELF::told(told, told.answer == KEPT::SAME ? "note.stands" : "note.kept");
}

void over(const KEPT::Told &told) {
  if (told.answer != KEPT::STANDS) return SHELF::told(told);
  QUESTION::raise(
    ::OVER,
    {.text = PIXELS::TEXT::get("shelf.over"),
     .answers =
       {PIXELS::TEXT::get("shelf.over.first"), PIXELS::TEXT::get(::CANCEL)}},
    SHELF::control(SHELF::EXPORT));
}

}  // namespace

void PIXELS::VIEWS::SHELF::open() {
  CHOOSER::raise(
    IMPORT, {.mode = CHOOSER::OPEN, .folder = ::begun()}, control(IMPORT));
}

void PIXELS::VIEWS::SHELF::save() {
  CHOOSER::raise(
    EXPORT,
    {.mode = CHOOSER::SAVE,
     .folder = ::begun(),
     .name = PIXELS::PALETTE::FILING::named(shown().name)},
    control(EXPORT));
}

void PIXELS::VIEWS::SHELF::files() {
  String path;
  if (CHOOSER::taken(IMPORT, path) && !path.empty()) fetch(path);
  if (CHOOSER::taken(EXPORT, path) && !path.empty()) write(path);
  if (QUESTION::taken(::OVER) == 0)
    KEPT::write(::asked.path, ::asked.palette, true, ::over);
}

void PIXELS::VIEWS::SHELF::fetch(const String &path) {
  const Whole document = DOCUMENTS::GET::front();
  ::visited(path);
  KEPT::fetch(path, [document](const KEPT::Told &told) {
    if (!told.palette.swatches.empty())
      static_cast<void>(PALETTE::take(document, told.palette));
    ::counted(told);
  });
}

void PIXELS::VIEWS::SHELF::write(const String &path) {
  if (!filled()) return;
  ::visited(path);
  ::asked = {path, shown()};
  KEPT::write(path, shown(), false, ::over);
}
