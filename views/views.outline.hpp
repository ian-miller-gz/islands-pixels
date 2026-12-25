// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <island/gui/gui.hpp>

#include "../viewport.hpp"

namespace PIXELS::VIEWS::OUTLINE {

void seat(
  GUI::Handle page, const String &id, const VIEWPORT::Window &part,
  Float scale);
void rings(
  GUI::Handle page, const String &id, const VIEWPORT::Window &part,
  Float scale);
void hide(GUI::Handle page, const String &id);
void hide(GUI::Handle page, const String &id, Whole count);

constexpr Whole RINGED = 8;

}  // namespace PIXELS::VIEWS::OUTLINE
