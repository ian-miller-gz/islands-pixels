// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "session.colours.hpp"

namespace {
using PIXELS::PALETTE::Colour;
using PIXELS::PALETTE::WHOLE;

struct Hand {
  Colour first = {0, 0, 0, WHOLE};
  Colour second = {WHOLE, WHOLE, WHOLE, WHOLE};
};
Hand hand;

}  // namespace

void PIXELS::SESSION::COLOURS::first(PALETTE::Colour colour) {
  ::hand.first = colour;
}

void PIXELS::SESSION::COLOURS::second(PALETTE::Colour colour) {
  ::hand.second = colour;
}

void PIXELS::SESSION::COLOURS::swap() {
  std::swap(::hand.first, ::hand.second);
}

auto PIXELS::SESSION::COLOURS::GET::first() -> PALETTE::Colour {
  return ::hand.first;
}

auto PIXELS::SESSION::COLOURS::GET::second() -> PALETTE::Colour {
  return ::hand.second;
}
