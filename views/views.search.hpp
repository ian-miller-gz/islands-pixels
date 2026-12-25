// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/gui.hpp>

#include "../tools.hpp"

namespace PIXELS::VIEWS::SEARCH {

using Choice = TOOLS::FILL::Choice;

struct Pair {
  STRING::Hot off = "", on = "";
};

struct Rows {
  STRING::Hot tolerance = "", corners = "";
  Pair every, shown;
};

auto turn(GUI::Handle page, const Rows &rows, const Choice &standing) -> Choice;

}  // namespace PIXELS::VIEWS::SEARCH
