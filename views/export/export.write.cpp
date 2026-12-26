// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "export.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace KEPT = SESSION::FILING;
namespace SENT = SESSION::EXPORT;

constexpr STRING::Hot BAR = "export.done", OVER = "export.over";

KEPT::Landed asked;

auto control() -> RAISED::Control {
  return EXPORT::stands() ? RAISED::Control{EXPORT::NAME, EXPORT::WRITE}
                          : RAISED::Control{"pixels", "door.export"};
}

void raised(const KEPT::Landed &landed) {
  ::asked = landed;
  QUESTION::raise(
    ::OVER,
    {.text = PIXELS::TEXT::fill("file.over", {FILES::named(landed.path)}),
     .answers =
       {PIXELS::TEXT::get("file.replace"), PIXELS::TEXT::get("shelf.cancel")}},
    ::control());
}

void written(const KEPT::Landed &landed) {
  if (landed.answer == KEPT::STANDS) return ::raised(landed);
  if (landed.answer != KEPT::DONE) return FILES::refused(landed);
  FOOT::note(FOOT::TOLD, "note.exported");
  if (EXPORT::stands() && EXPORT::standing().document == landed.document)
    RAISED::lower();
}

}  // namespace

void PIXELS::VIEWS::EXPORT::write(GUI::Handle page) {
  const auto &[document, folder, name, scale] = standing();
  Flag working = SENT::GET::working(document);
  if (GUI::GET::clicked(page, WRITE)) {
    if (working)
      SENT::halt(document);
    else
      SENT::write(document, folder + "/" + name, scale, false);
    working = SENT::GET::working(document);
  }
  GUI::set(
    page, WRITE,
    GUI::Text{PIXELS::TEXT::get(working ? "shelf.cancel" : WRITE)});
  GUI::set(page, ::BAR, GUI::Visibility{working});
  GUI::set(page, ::BAR, GUI::Fraction{SENT::GET::done(document)});
}

void PIXELS::VIEWS::EXPORT::landed() {
  const auto &[kind, answer, document, path, scale] = ::asked;
  if (QUESTION::taken(::OVER) == 0) SENT::write(document, path, scale, true);
  for (const KEPT::Landed &one : KEPT::GET::landed())
    if (one.kind == KEPT::EXPORTED) ::written(one);
}
