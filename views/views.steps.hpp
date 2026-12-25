// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::VIEWS::STEPS {

constexpr Whole CELL = 0, WINDOW = 10, PULL = 20, ACT = 30, PIECE = 40;
constexpr Whole SELECTION = 50;
constexpr Whole BESIDE = 35;

struct Step {
  STRING::Hot name = "";
  Whole rank = 0;
  auto (*escape)() -> Flag = nullptr;
  auto (*enter)() -> Flag = nullptr;
  auto (*stands)() -> Flag = nullptr;
};

struct Walk {
  auto (*undo)() -> Flag = nullptr;
  auto (*redo)() -> Flag = nullptr;
  auto (*undoable)() -> Flag = nullptr;
  auto (*redoable)() -> Flag = nullptr;
};

auto offer(const Step &step) -> Flag;

auto offer(const Walk &walk) -> Flag;

void escape();

void enter();

void undo();

void redo();

namespace GET {

auto standing() -> Flag;

auto undoable() -> Flag;

auto redoable() -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::STEPS
