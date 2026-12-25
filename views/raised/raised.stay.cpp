// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

struct Kept {
  String id;
  Whole rows = 0, first = 0, cursor = 0;
};
Vector<Kept> lists;

void left() {
  ::lists.clear();
  const GUI::Handle page = RAISED::GET::page();
  if (page == GUI::NONE) return;
  GUI::edit(page, "");
  for (const String &id : FACE::GET::lists(RAISED::GET::standing()))
    ::lists.push_back(
      {id, GUI::GET::rows(page, id.c_str()), GUI::GET::first(page, id.c_str()),
       GUI::GET::cursor(page, id.c_str())});
}

void stood() {
  const RAISED::Window *stands = RAISED::window();
  if (stands == nullptr) return;
  RAISED::settle();
  if (stands->opened != nullptr) stands->opened();
  const GUI::Handle page = RAISED::GET::page();
  for (const Kept &one : ::lists) {
    const STRING::Hot id = one.id.c_str();
    if (GUI::GET::rows(page, id) == 0) GUI::set(page, id, GUI::Rows{one.rows});
    GUI::set(page, id, GUI::Cursor{one.cursor});
    GUI::set(page, id, GUI::Scroll{one.first});
  }
}

const Flag filed = FACE::offer(
  FACE::Stay{.name = RAISED::PLATE, .left = ::left, .stood = ::stood});

}  // namespace
