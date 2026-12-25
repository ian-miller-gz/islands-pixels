// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.surface.hpp"

namespace PIXELS::VIEWS::ANTS {

enum Slot { STANDING, HAND, LOOSE };

void show(Whole document, Slot slot, const PICTURE::Selection &mask);

void shift(Whole document, Slot slot, PICTURE::Cell at);

void hide(Whole document, Slot slot);

void moving(Flag moves);

void lay(Whole region, const SURFACE::Look &look, GFX::Pass &pass);

void close();

namespace GET {

auto shown(Whole document, Slot slot) -> Flag;

auto moving() -> Flag;

auto phase() -> Float;

auto uploads() -> Whole;

}  // namespace GET

}  // namespace PIXELS::VIEWS::ANTS
