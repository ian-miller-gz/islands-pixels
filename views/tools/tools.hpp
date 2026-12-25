// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"

namespace PIXELS::VIEWS::PANEL {

constexpr STRING::Hot HANDLE = "tools.handle";

struct Born {
  GUI::Handle page = GUI::NONE;
  Whole generation = 0;
};

auto anew(GUI::Handle page, Born &born) -> Flag;

void hold(GUI::Handle page);

void dock(GUI::Handle page);

void settle(GUI::Handle page);

void loosen(GUI::Handle page);

}  // namespace PIXELS::VIEWS::PANEL
