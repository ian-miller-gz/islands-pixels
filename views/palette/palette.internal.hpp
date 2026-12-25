// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::PALETTE {

constexpr STRING::Hot PAGE = "palette", LIST = "palette.rows";
constexpr STRING::Hot NAME = "palette.name", CELL = ".cell.";
constexpr STRING::Hot DOOR = "palette.menu";
constexpr STRING::Hot GIVEN = "swatches.given";

auto shown() -> const PIXELS::PALETTE::Palette &;

auto part(GUI::Handle page, const String &id) -> Whole;

void choose(Whole document, Whole swatch, Place hand = FIRST);

void reveal(Whole document, Whole swatch);

void naming();
void presses();

auto lifted() -> Whole;

auto carries() -> Flag;

void buttons();

void add(Whole document);

void remove(Whole document);

void begin(Whole document);

void machines();

void machined();

void wearing();

void rename(Whole document);

void rows();

void dress();

}  // namespace PIXELS::VIEWS::PALETTE
