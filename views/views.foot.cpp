// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>
#include <string_view>
#include <utility>

#include "../text.hpp"
#include "../work.hpp"
#include "views.face.hpp"
#include "views.foot.hpp"
#include "views.frame.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot BASE = "pixels", NOTE = "foot.note";
constexpr STRING::Hot CLEAR = "foot.clear";
constexpr STRING::Hot READINGS[] = {
  "foot.place", "foot.colour", "foot.size", "foot.zoom"};
constexpr STRING::Hot STYLES[] = {"muted", "muted", "refused"};
constexpr Whole RANKS = std::size(::STYLES), LAST = 1000;

String said[std::size(::READINGS)];
String notes[::RANKS];

void acting() {
  const STRING::Hot id = WORK::ACTS::GET::note();
  static Flag ours = false;
  const Flag stands = !std::string_view(id).empty();
  if (stands) FOOT::note(FOOT::WORKING, id);
  if (!stands && ours) FOOT::lower(FOOT::WORKING);
  ours = stands;
}

void laid() {
  const GUI::Handle page = FACE::GET::page(::BASE);
  for (Whole reading = 0; reading < std::size(::READINGS); ++reading)
    GUI::set(
      page, ::READINGS[reading], GUI::Text{std::exchange(::said[reading], {})});
  Whole rank = ::RANKS - 1;
  while (rank > 0 && ::notes[rank].empty()) --rank;
  GUI::set(page, ::NOTE, GUI::Style{::STYLES[rank]});
  GUI::set(page, ::NOTE, GUI::Text{::notes[rank]});
}

void turned() {
  ::acting();
  ::laid();
}

const Flag filed = VIEWS::offer(
  Turn{.name = "foot", .stage = TURN, .rank = ::LAST, .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::FOOT::say(Reading reading, const String &text) {
  ::said[reading] = text;
}

auto PIXELS::VIEWS::FOOT::written(PALETTE::Colour colour) -> String {
  if (colour.alpha == 0) return PIXELS::TEXT::get(::CLEAR);
  return "#" + PALETTE::HEX::written(colour, colour.alpha != PALETTE::WHOLE);
}

void PIXELS::VIEWS::FOOT::note(
  Rank rank, const String &id, const Vector<String> &parts) {
  ::notes[rank] = PIXELS::TEXT::fill(id, parts);
}

void PIXELS::VIEWS::FOOT::lower(Rank rank) { ::notes[rank].clear(); }

auto PIXELS::VIEWS::FOOT::GET::note() -> const String & {
  for (Whole rank = ::RANKS - 1; rank > 0; --rank)
    if (!::notes[rank].empty()) return ::notes[rank];
  return ::notes[TOLD];
}
