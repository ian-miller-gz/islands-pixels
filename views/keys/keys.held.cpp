// SPDX-License-Identifier: AGPL-3.0-or-later
#include "keys.hpp"

#include <algorithm>

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

struct Held {
  STRING::Hot area = "", act = "", key = "";
};
constexpr Held HELD[] = {
  {"Draw", "Straight, square or every match", "Shift"},
  {"Draw", "From centre", "Ctrl"},
  {"Draw", "Pick a colour", "Alt"},
  {"Draw", "Move the shape", "Space"},
  {"Select", "Place", "Enter"},
  {"Select", "Add", "Shift"},
  {"Select", "Subtract", "Alt"},
  {"Select", "Intersect", "Shift+Alt"},
  {"Select", "Move a copy", "Ctrl"},
  {"Layers", "Show one alone", "Alt"},
  {"Canvas", "Hand", "Space"},
  {"Canvas", "Scroll across", "Shift+Wheel"},
  {"Canvas", "Zoom", "Ctrl+Wheel"},
  {"Program", "Full screen", "F11"}};

const Flag filed = std::ranges::all_of(::HELD, [](const Held &one) {
  return HEARING::offer(
    HEARING::Act{{.area = one.area, .act = one.act, .held = one.key}});
});

}  // namespace
