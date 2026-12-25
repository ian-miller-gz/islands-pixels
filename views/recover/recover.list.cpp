// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "recover.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace KEPT = SESSION::RECOVER;

void told(Flag whole) {
  if (!whole) FOOT::note(FOOT::TOLD, "note.unread");
}

auto marked() -> Whole {
  const Vector<Whole> rows = RECOVER::GET::rows();
  const auto at = std::ranges::find_if(rows, [](Whole entry) {
    return KEPT::GET::entries()[entry].file == RECOVER::standing().marked;
  });
  return at == rows.end() ? NONE : Whole(at - rows.begin());
}

}  // namespace

auto PIXELS::VIEWS::RECOVER::GET::rows() -> Vector<Whole> {
  if (mode() == OFFER) return KEPT::GET::offered(standing().path);
  Vector<Whole> all(mode() == AWAY ? 0 : KEPT::GET::entries().size());
  for (Whole entry = 0; entry < all.size(); ++entry) all[entry] = entry;
  return all;
}

void PIXELS::VIEWS::RECOVER::chosen(GUI::Handle page) {
  const Vector<Whole> rows = GET::rows();
  const Whole cursor = GUI::GET::cursor(page, ROWS);
  if (GUI::GET::selected(page, ROWS) && cursor < rows.size())
    standing().marked = KEPT::GET::entries()[rows[cursor]].file;
  const Whole place = ::marked();
  const Flag able =
    place != NONE && KEPT::GET::entries()[rows[place]].health != JOURNAL::NEWER;
  GUI::set(page, ROWS, GUI::Cursor{place});
  GUI::set(page, OPEN, GUI::Style{able ? "call" : "paper.idle"});
  const Flag asked =
    GUI::GET::clicked(page, OPEN) || GUI::GET::activated(page, ROWS);
  if (!asked || !able) return;
  if (KEPT::open(rows[place], ::told)) RAISED::lower();
}
