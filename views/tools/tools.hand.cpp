// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "tools.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using ROSTER::Tool;

constexpr STRING::Hot HAND = "hand", REST = "entry";

String worn;
PANEL::Born born;

auto handed(const Tool &tool) -> Flag {
  return std::string_view(tool.name) == ROSTER::GET::hand().name;
}

void chosen(GUI::Handle page) {
  for (const Tool &tool : ROSTER::GET::tools())
    if (GUI::GET::clicked(page, tool.button)) {
      if (FACE::GET::over() == page) ROSTER::take(tool.name);
      return;
    }
}

void dressed(GUI::Handle page) {
  for (const Tool &tool : ROSTER::GET::tools()) {
    const Flag hand = ::handed(tool);
    GUI::set(page, tool.button, GUI::Style{hand ? ::HAND : ::REST});
    if (*tool.page != '\0' && !hand)
      GUI::set(page, tool.page, GUI::Visibility{false});
  }
  const STRING::Hot options = ROSTER::GET::hand().page;
  if (*options != '\0') GUI::set(page, options, GUI::Visibility{true});
}

}  // namespace

void PIXELS::VIEWS::PANEL::hold(GUI::Handle page) {
  ::chosen(page);
  const STRING::Hot hand = ROSTER::GET::hand().name;
  const Flag fresh = anew(page, ::born);
  if (!fresh && ::worn == hand) return;
  ::worn = hand;
  ::dressed(page);
}

auto PIXELS::VIEWS::PANEL::GET::options() -> Float {
  const STRING::Hot options = ROSTER::GET::hand().page;
  if (*options == '\0') return 0.0f;
  return GUI::GET::extent(FACE::GET::page(PAGE), options).h;
}
