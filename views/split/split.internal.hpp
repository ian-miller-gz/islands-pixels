// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../cartridge.hpp"
#include "../views.face.hpp"
#include "split.hpp"

namespace PIXELS::VIEWS::SPLIT {

constexpr STRING::Hot NAME = "split", BASE = "pixels";
constexpr STRING::Hot PAGES[] = {"upper", "lower"};
constexpr STRING::Hot GRIP = "split.bar";

struct Standing {
  Flag open = false;
  Float share = SHARE;
  Whole alone = NONE;
  Whole focus = UPPER;
};

auto state() -> const Standing &;

void begin(const Standing &wanted);

void stand(const Standing &wanted);

void settle();

auto taker() -> const Taker &;

auto whole() -> ROOM::Box;

auto shown(Whole region) -> Flag;

auto box(Whole region) -> ROOM::Box;

auto parts() -> Parts;

auto views() -> const Vector<View> &;

auto named(Whole region) -> STRING::Hot;

void name(Whole region, STRING::Hot view);

auto view(STRING::Hot name) -> const View *;

void pull();

void seat();

auto gripped() -> Flag;

void grip();

void loosen();

void press(Whole region);

void dress(Whole region);

void turn(Whole region);

auto told(const View &view) -> String;

void row(Whole region, Float west, Float east);

void put(GUI::Handle page, const String &id, Float x, Float w);

}  // namespace PIXELS::VIEWS::SPLIT
