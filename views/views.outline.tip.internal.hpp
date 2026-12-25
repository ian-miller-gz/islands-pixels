// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

#include "views.outline.tip.hpp"

namespace PIXELS::VIEWS::OUTLINE::TIP {

auto wanted(Whole region) -> Drawn;

void hang(Whole region, Drawn &drawn, Flag anew);

void move(GUI::Handle page, const Drawn &drawn);

}  // namespace PIXELS::VIEWS::OUTLINE::TIP
