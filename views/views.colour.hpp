// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../palette.hpp"
#include "views.colour.rider.hpp"

namespace PIXELS::VIEWS::COLOUR {

constexpr STRING::Hot NAME = "colour";
using PIXELS::PALETTE::Colour;
using PIXELS::PALETTE::HSV::Mix;

void raise(const Subject &subject);

void give(Colour colour);

void give(const Mix &mix);

void call(const String &name);

struct Mark {
  Colour colour;
  Mix mix;
  String name;
};
void back(const Mark &mark);

auto begin() -> Flag;

void end(Flag kept);

void tell();

struct Frames {
  Whole changed = 0, shown = 0;
};
namespace GET {

auto standing() -> Flag;

auto subject() -> Subject;

auto trial() -> Colour;
auto now() -> Mark;

auto first() -> const Mark &;

auto differs() -> Flag;

auto whole() -> Flag;

auto worn(Whole document) -> PIXELS::PALETTE::Palette;

auto frames() -> Frames;

}  // namespace GET

}  // namespace PIXELS::VIEWS::COLOUR
