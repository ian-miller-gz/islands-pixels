// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "raised.internal.hpp"
#include "raised.menu.hpp"

auto PIXELS::VIEWS::RAISED::leave(Leaving how) -> Flag {
  const Window *stands = window();
  Standing &now = state();
  if (stands == nullptr || now.leaves) return true;
  if (stands->leaving != nullptr) {
    now.leaves = true;
    const Flag goes = stands->leaving(how);
    now.leaves = false;
    if (!goes) return false;
  }
  GUI::edit(GET::page(), "");
  if (std::string_view(MENU::GET::raiser().page) == now.name) MENU::lower();
  now.name = "";
  return true;
}

void PIXELS::VIEWS::RAISED::lower() { static_cast<void>(leave(CALLED)); }

auto PIXELS::VIEWS::RAISED::GET::standing() -> STRING::Hot {
  return state().name;
}

auto PIXELS::VIEWS::RAISED::GET::at() -> const Control & {
  static const Control NOWHERE;
  return window() == nullptr ? NOWHERE : state().hung.at.control;
}

auto PIXELS::VIEWS::RAISED::GET::page() -> GUI::Handle {
  return window() == nullptr ? GUI::NONE : FACE::GET::page(state().name);
}

auto PIXELS::VIEWS::RAISED::GET::inside() -> GFX::Viewport {
  if (window() == nullptr) return {};
  const auto [x, y, w, h] = state().hung.box;
  return ROOM::placed({x, y + HEAD, w, h - HEAD});
}
