// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::SHELF {

constexpr STRING::Hot LIST = "shelf.rows", EMPTY = "shelf.none";
constexpr STRING::Hot IMPORT = "shelf.import", EXPORT = "shelf.export";
constexpr STRING::Hot PAGE = "palette", RAISER = "palette.name";
constexpr STRING::Hot OTHER = "palette.saveas";

constexpr Whole ACROSS = 32;
constexpr Float WIDE = 280.0f;

auto shown() -> const PIXELS::PALETTE::Palette &;

auto filled() -> Flag;

auto standing() -> Flag;

auto control(STRING::Hot id) -> RAISED::Control;

void call(Whole document, const String &name);

void told(const SESSION::SHELF::Told &told, STRING::Hot done = "");

struct Line {
  String head;
  Whole offer = NONE;
};

auto lines() -> const Vector<Line> &;

void groups(GUI::Handle page);

void presses();

void keep(Whole document, const PIXELS::PALETTE::Palette &palette);

void answers();

void open();
void save();

void files();

void rows();

struct Strip {
  String head, name;
  Whole count = 0;
  Vector<PIXELS::PALETTE::Colour> colours;
  Flag marked = false, idle = false;
  auto operator==(const Strip &) const -> Flag = default;
};

auto written(GUI::Handle page, const String &row, const Strip &strip) -> Flag;

}  // namespace PIXELS::VIEWS::SHELF
