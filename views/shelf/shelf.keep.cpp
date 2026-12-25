// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace KEPT = SESSION::SHELF;
using PIXELS::PALETTE::Palette;

constexpr STRING::Hot REPLACE = "shelf.replace", REMOVE = "shelf.remove";
constexpr STRING::Hot CANCEL = "shelf.cancel";
enum Answer { FIRST, SECOND };

struct Asked {
  Whole document = 0;
  Palette palette;
  String file;
};
Asked asked;

void landed(const KEPT::Told &told) {
  if (told.answer != KEPT::STANDS) {
    if (told.answer == KEPT::DONE || told.answer == KEPT::SAME)
      SHELF::call(::asked.document, told.palette.name);
    return SHELF::told(told, "note.kept");
  }
  QUESTION::raise(
    ::REPLACE,
    {.text = PIXELS::TEXT::fill("shelf.replace", {told.palette.name}),
     .answers =
       {PIXELS::TEXT::get("shelf.replace.first"),
        PIXELS::TEXT::get("shelf.replace.second"),
        PIXELS::TEXT::get(::CANCEL)}},
    {SHELF::PAGE, SHELF::OTHER});
}

void replaced(Whole answer) {
  if (answer == ::FIRST) KEPT::keep(::asked.palette, KEPT::REPLACING, ::landed);
  if (answer == ::SECOND) KEPT::keep(::asked.palette, KEPT::BESIDE, ::landed);
}

}  // namespace

void PIXELS::VIEWS::SHELF::keep(Whole document, const Palette &palette) {
  ::asked = {.document = document, .palette = palette, .file = {}};
  KEPT::keep(palette, KEPT::ASKING, ::landed);
}

void PIXELS::VIEWS::SHELF::keep() {
  if (!GET::able()) return;
  if (SESSION::LIBRARY::own(shown().name) == nullptr) return keepas();
  ::asked = {DOCUMENTS::GET::front(), shown(), {}};
  KEPT::keep(shown(), KEPT::REPLACING, ::landed);
}

void PIXELS::VIEWS::SHELF::remove() {
  const auto *own = SESSION::LIBRARY::own(shown().name);
  if (own == nullptr) return;
  ::asked = {.file = own->file};
  QUESTION::raise(
    ::REMOVE,
    {.text = PIXELS::TEXT::fill("shelf.remove", {own->palette.name}),
     .answers =
       {PIXELS::TEXT::get("shelf.remove.first"), PIXELS::TEXT::get(::CANCEL)}},
    {PAGE, RAISER});
}

void PIXELS::VIEWS::SHELF::answers() {
  if (const Whole answer = QUESTION::taken(::REPLACE); answer != NONE)
    ::replaced(answer);
  if (QUESTION::taken(::REMOVE) == ::FIRST)
    KEPT::remove(
      ::asked.file, [](const KEPT::Told &told) { SHELF::told(told); });
}

void PIXELS::VIEWS::SHELF::renamed(const Palette &palette, const String &name) {
  const Whole offer = SESSION::LIBRARY::found(palette);
  if (offer == NONE) return;
  const String file = SESSION::LIBRARY::GET::offers()[offer].file;
  if (!file.empty())
    KEPT::rename(file, name, [](const KEPT::Told &told) { SHELF::told(told); });
}
