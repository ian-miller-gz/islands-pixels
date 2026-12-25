// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.colours.hpp"
#include "session.values.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using PALETTE::Colour;

template <auto GET, void (*SET)(Colour)>
auto row(STRING::Hot key) -> VALUES::Row {
  return {
    .key = key,
    .first = PALETTE::HEX::written(GET(), true),
    .get = [](Whole) { return PALETTE::HEX::written(GET(), true); },
    .set =
      [](Whole, const String &text) {
        Colour colour;
        if (!PALETTE::HEX::colour(text, colour)) return false;
        SET(colour);
        return true;
      }};
}

const Flag filed =
  VALUES::offer(::row<COLOURS::GET::first, COLOURS::first>("colour.first")) &&
  VALUES::offer(::row<COLOURS::GET::second, COLOURS::second>("colour.second"));

}  // namespace
