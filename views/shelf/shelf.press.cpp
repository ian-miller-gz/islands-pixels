// SPDX-License-Identifier: AGPL-3.0-or-later
#include "shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

void taken(GUI::Handle page) {
  const Whole row = GUI::GET::cursor(page, SHELF::LIST);
  const Vector<SHELF::Line> &lines = SHELF::lines();
  if (row >= lines.size() || lines[row].offer == NONE) return;
  static_cast<void>(VIEWS::PALETTE::take(
    DOCUMENTS::GET::front(),
    SESSION::LIBRARY::GET::offers()[lines[row].offer].palette));
}

void passed(GUI::Handle page) {
  static Whole last = 0;
  const Vector<SHELF::Line> &lines = SHELF::lines();
  Whole row = GUI::GET::cursor(page, SHELF::LIST);
  if (row + 1 < lines.size() && lines[row].offer == NONE) {
    row = row > 0 && row < last ? row - 1 : row + 1;
    GUI::set(page, SHELF::LIST, GUI::Cursor{row});
  }
  last = row;
}

}  // namespace

void PIXELS::VIEWS::SHELF::presses() {
  const GUI::Handle page = RAISED::GET::page();
  if (GUI::GET::activated(page, LIST)) ::taken(page);
  groups(page);
  ::passed(page);
  if (GUI::GET::clicked(page, IMPORT)) open();
  if (GUI::GET::clicked(page, EXPORT) && filled()) save();
}
