// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include <island/gui/tip.hpp>

#include "../../text.hpp"
#include "split.tabs.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot CLOSER = "region.cross.tooltip";
constexpr STRING::Hot CHOSEN = "selected", REST = "entry";
constexpr Float SIZE = 14.0f, WEST = 8.0f, GAP = 4.0f, CROSS = 20.0f;
constexpr Float LONGEST = 128.0f, ROUND = WEST + GAP + CROSS;

auto name(Whole slot) -> String { return std::format("region.name.{}", slot); }

}  // namespace

auto PIXELS::VIEWS::SPLIT::tab(Whole slot) -> String {
  return std::format("region.tab.{}", slot);
}

auto PIXELS::VIEWS::SPLIT::cross(Whole slot) -> String {
  return std::format("region.cross.{}", slot);
}

auto PIXELS::VIEWS::SPLIT::wanted(const String &text) -> Float {
  return ::ROUND + std::min(std::ceil(ROOM::wide(text, ::SIZE)), ::LONGEST);
}

void PIXELS::VIEWS::SPLIT::write(
  GUI::Handle page, Whole slot, const Place &place, const String &text,
  Flag front) {
  const String id = tab(slot), closer = cross(slot);
  const Float room = place.w - ::ROUND;
  const String shown = ROOM::cut(text, ::SIZE, room);
  put(page, id, place.x, place.w);
  put(page, ::name(slot), ::WEST, room);
  put(page, closer, place.w - ::CROSS, ::CROSS);
  GUI::set(page, id.c_str(), GUI::Style{front ? ::CHOSEN : ::REST});
  GUI::set(page, ::name(slot).c_str(), GUI::Text{shown});
  GUI::TIP::note(page, id.c_str(), shown == text ? "" : text);
  GUI::TIP::note(page, closer.c_str(), PIXELS::TEXT::get(::CLOSER));
}
