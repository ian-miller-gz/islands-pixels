// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

#include "../palette.hpp"

namespace PIXELS::VIEWS::PALETTE {

enum Place { SWATCH, FIRST, SECOND, NOWHERE };

struct Press {
  Whole document = 0;
  Whole swatch = NONE;
  Place place = NOWHERE;
  Flag twice = false;
};

struct Taker {
  STRING::Hot name = "";
  auto (*take)(const Press &press) -> Flag = nullptr;
};

auto offer(const Taker &taker) -> Flag;

void press(const Press &press);

auto take(Whole document, const PIXELS::PALETTE::Palette &palette) -> Flag;

auto held(PIXELS::PALETTE::Colour colour) -> PIXELS::PALETTE::Colour;

void aim(Whole document, Whole swatch, Place hand = FIRST);

void paste(Whole document, const String &text);

void wear(Whole document);

struct Worn {
  Flag stands = false;
  Whole frames = 0;
  Float seconds = 0.0f;
};

namespace GET {

auto page() -> GUI::Handle;

auto aimed(Whole document, Place hand = FIRST) -> Whole;

auto gap(Whole document) -> Whole;

auto worn() -> const Worn &;

auto taken() -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::PALETTE
