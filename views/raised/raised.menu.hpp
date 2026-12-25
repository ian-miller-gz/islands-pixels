// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "raised.hpp"

namespace PIXELS::VIEWS::MENU {

struct Row {
  STRING::Hot menu = "";
  STRING::Hot id = "";
  Whole rank = 0;
  void (*act)() = nullptr;
  auto (*able)() -> Flag = nullptr;
  auto (*ticked)() -> Flag = nullptr;
  STRING::Hot key = "";
};

struct Item {
  String text;
  Flag able = true, ticked = false;
  Flag begins = false;
};

auto offer(const Row &row) -> Flag;

void raise(STRING::Hot menu, const RAISED::Control &at);

void raise(
  STRING::Hot whose, const Vector<Item> &items, const RAISED::Control &at);

auto taken(STRING::Hot whose) -> Whole;

void lower();

namespace GET {

auto standing() -> STRING::Hot;

auto raiser() -> const RAISED::Control &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::MENU
