// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <common.hpp>
#include <island/gui/gui.hpp>

namespace PIXELS::VIEWS::NUMBER {

enum Rise { EVEN, RISING };

struct Cell {
  STRING::Hot id = "";
  Integer value = 0, least = 0, most = 1;
  Rise rise = EVEN;
};

auto given(GUI::Handle page, STRING::Hot id, Integer standing, Rise rise = EVEN)
  -> Integer;
auto turned(GUI::Handle page, STRING::Hot id) -> Flag;
void write(GUI::Handle page, const Cell &cell);
void type(GUI::Handle page, STRING::Hot id, Integer value);
auto reached(Whole side, Whole standing) -> Whole;

namespace BAR {

auto named(STRING::Hot id) -> String;
auto stands(GUI::Handle page, STRING::Hot id) -> Flag;

auto place(Integer number, Rise rise) -> Integer;
auto number(Integer place, Rise rise) -> Integer;

void write(GUI::Handle page, const Cell &cell);

}  // namespace BAR

}  // namespace PIXELS::VIEWS::NUMBER
