// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"

namespace PIXELS::VIEWS::CONVERT {

constexpr STRING::Hot NAME = "convert", CREATE = "convert.create";
constexpr STRING::Hot REST = "place", LIT = "selected", IDLE = "idle";

namespace MAKER = SESSION::CONVERT;
namespace PURE = PIXELS::CONVERT;
using PURE::SIZE::Sides;

auto numbers() -> Numbers &;

auto own() -> Sides;

auto most() -> Sides;

void light(GUI::Handle page, STRING::Hot id, Flag on, Flag able = true);

enum Door { IMPORT, REDUCE };

auto door() -> Door;

auto asked() -> PURE::STAGES::Ask;

void begin();

void size(GUI::Handle page);
void colours(GUI::Handle page);
void dither(GUI::Handle page);

void shelf(GUI::Handle page);

auto shut(GUI::Handle page) -> Flag;

auto rowed(Whole row) -> const PIXELS::PALETTE::Palette &;
auto counted() -> Whole;
auto called(Whole row) -> String;

auto standing() -> Whole;

auto palette() -> const PIXELS::PALETTE::Palette &;

auto wear() -> PURE::STAGES::Wear;

void choose();

void chosen();

void create(GUI::Handle page);

void forget();

void tried();

}  // namespace PIXELS::VIEWS::CONVERT
