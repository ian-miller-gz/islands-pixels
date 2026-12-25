// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

#include "../../tools.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::BRUSH {

constexpr STRING::Hot WINDOW = "brush";
constexpr STRING::Hot SHAPE = "brush.tip";

void begin(Whole document, Flag straight);

void reach(VIEWPORT::Point at);

void release();

auto drop() -> Flag;

void raise();

void patterned(GUI::Handle page, Choice &choice);

auto mark(Flag round) -> STRING::Hot;

namespace GET {

auto standing() -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::BRUSH
