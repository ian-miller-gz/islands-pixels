// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.hpp"

void PIXELS::VIEWS::PANEL::loosen(GUI::Handle page) {
  if (GUI::GET::seated(page) || GUI::GET::held(page)) return;
  if (!GUI::GET::editing(page).empty()) GUI::edit(page, "");
}
