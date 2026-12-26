// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "session.documents.hpp"
#include "session.file.hpp"
#include "session.folders.hpp"
#include "session.kept.internal.hpp"
#include "session.recent.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;

Vector<Whole> coming, seen;

auto filed(Whole document) -> Flag {
  return !FILING::GET::path(document).empty();
}

void opened(Whole document) {
  if (::filed(document)) ::coming.push_back(document);
}

void closed(Whole document) {
  if (std::erase(::coming, document) > 0 || !::filed(document)) return;
  const Flag shown = std::ranges::contains(::seen, document);
  if (shown || !KEPT::known(document)) KEPT::note(document);
}

void heard() {
  constexpr FOLDERS::Use USES[] = {
    FOLDERS::OPEN, FOLDERS::SAVE, FOLDERS::EXPORT};
  for (const FILING::Landed &one : FILING::GET::landed()) {
    const Flag gone =
      one.kind == FILING::OPENED && one.answer == FILING::ABSENT;
    if (gone) RECENT::drop(one.path);
    if (one.answer != FILING::DONE) continue;
    FOLDERS::set(USES[one.kind], one.path);
    if (one.kind != FILING::EXPORTED) RECENT::visit(one.path);
  }
}

void noted() {
  for (const VALUES::Row &row : VALUES::GET::rows())
    if (row.whose == VALUES::USER)
      KEPT::note(KEPT::user(), row.key, row.get(NONE));
}

const Flag offered = DOCUMENTS::offer(
  {.name = "kept", .opened = ::opened, .closed = ::closed, .first = true});

}  // namespace

void PIXELS::SESSION::KEPT::turn(const Vector<Whole> &shown) {
  ::heard();
  ::noted();
  ::seen.clear();
  for (const Whole document : shown)
    if (::filed(document) && !std::ranges::contains(::coming, document)) {
      ::seen.push_back(document);
      note(document);
    }
  write(user(), false);
  write(pictures(), false);
}

void PIXELS::SESSION::KEPT::finish() {
  ::noted();
  for (const Whole document : DOCUMENTS::GET::all()) ::closed(document);
  write(user(), true);
  write(pictures(), true);
}

auto PIXELS::SESSION::KEPT::arrived() -> Vector<Whole> {
  return std::exchange(::coming, {});
}
