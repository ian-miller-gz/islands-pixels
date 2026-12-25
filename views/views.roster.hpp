// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../keys.hpp"

namespace PIXELS::VIEWS::ROSTER {

struct Tip {
  Whole size = 0;
  Flag round = true, inked = false;
};

struct Tool {
  STRING::Hot name = "";
  STRING::Hot button = "";
  STRING::Hot page = "";
  KEYS::Row key;
  auto (*tip)() -> Tip = nullptr;
  Flag picks = false;
  void (*step)(Integer steps) = nullptr;
  Whole rank = 0;
};

struct Hearer {
  STRING::Hot name = "";
  void (*turned)(STRING::Hot from, STRING::Hot to) = nullptr;
};

auto offer(const Tool &tool) -> Flag;

auto offer(const Hearer &hearer) -> Flag;

void take(STRING::Hot name);

namespace GET {

auto hand() -> const Tool &;

auto tools() -> const Vector<Tool> &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::ROSTER
