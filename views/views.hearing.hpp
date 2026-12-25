// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <string_view>

#include <common.hpp>
#include <island/gui/gui.hpp>

#include "../keys.hpp"

namespace PIXELS::VIEWS::HEARING {

enum Answer { PASSED, TAKEN };

struct Act {
  KEYS::Row row;
  auto (*act)() -> Flag = nullptr;
  Flag edits = false;
};

struct Gate {
  STRING::Hot name = "";
  Whole rank = 0;
  auto (*hear)(const KEYS::Chord &struck, Flag repeated) -> Answer = nullptr;
};

constexpr Whole CELL = 0, QUESTION = 10, MENU = 20, WINDOW = 30, REGIONS = 40;

auto offer(const Act &act) -> Flag;

auto offer(const Gate &gate) -> Flag;

void silence(auto (*asked)()->Flag);

void give(GUI::Handle document);

void take();

void focused(auto (*asked)()->STRING::Hot);

void lend(auto (*polled)()->Flag);

void pressed(void (*told)());

auto spelled(const KEYS::Row &row) -> String;

auto spelled(std::string_view area, std::string_view act) -> String;

void hear();

namespace GET {

auto rows() -> const Vector<KEYS::Row> &;

auto listed() -> const Vector<KEYS::Row> &;

auto silent() -> Flag;

auto act(const KEYS::Chord &struck) -> Act;

auto given() -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::HEARING
