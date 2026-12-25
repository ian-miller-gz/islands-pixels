// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

#include "../tools.hpp"
#include "views.press.hpp"

namespace PIXELS::VIEWS::SELECTION {

using TOOLS::SELECT::Join;

struct Picker {
  STRING::Hot tool = "";
  void (*still)(const PRESS::Pull &pull) = nullptr;
};

auto offer(const Picker &picker) -> Flag;

auto still(const PRESS::Pull &pull) -> Flag;

auto join(const PRESS::Pull &pull) -> Join;

void choose(Join join);

auto vacant(Whole document) -> Flag;

auto take(Whole document, const PICTURE::Mask &mask, Join join) -> Flag;

void all(Whole document);
void none(Whole document);
void rest(Whole document);

void last(Whole document);

void cover(Whole document);

constexpr STRING::Hot TURNS = "turn.rows";

struct Options {
  STRING::Hot panel = "";
  Float deep = 0.0f;
};

void hang(GUI::Handle page, const Options &options);

struct Told {
  Flag stands = false;
  Float seconds = 0.0f;
};

void tell(const Told &told);

namespace GET {

auto join() -> Join;

auto picks() -> Flag;

auto last(Whole document) -> PICTURE::Selection;

auto told() -> const Told &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::SELECTION
