// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <common.hpp>
#include <island/gui/gui.hpp>

namespace PIXELS::VIEWS::SIZED {

constexpr STRING::Hot NEW = "new";

void select();
auto trim(Whole document) -> Flag;

void cells(GUI::Handle page);
void written(GUI::Handle page);
void places(GUI::Handle page);

}  // namespace PIXELS::VIEWS::SIZED
