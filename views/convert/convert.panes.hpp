// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.hpp"

namespace PIXELS::VIEWS::CONVERT {

void panes(GUI::Handle page);
void lay(GFX::Pass &pass, const GFX::Viewport &inside);
void close();

auto dressed(GUI::Handle page) -> PURE::PANE::Dress;

void write(
  Whole plate, Whole place, const PURE::Source *source, Sides made,
  const PURE::PANE::Look &look, PURE::PANE::Kept &kept);

auto pull(
  GUI::Handle page, const VIEWPORT::Stand &stand, Sides made, Whole side)
  -> VIEWPORT::Stand;

auto strayed(const VIEWPORT::Stand &stand, Sides made, Whole side)
  -> VIEWPORT::Stand;

void release();

}  // namespace PIXELS::VIEWS::CONVERT
