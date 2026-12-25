// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../viewport.hpp"

namespace PIXELS::VIEWS::PRESS {

constexpr STRING::Hot VIEW = "canvas";
constexpr STRING::Hot BOARD = "canvas.board";

constexpr Whole HAND = 0, PICK = 1, FRAME = 2, PIECE = 3, TOOL = 4;

struct Pull {
  Whole region = 0, document = 0;
  VIEWPORT::Point from, to;
  Flag opened = false, standing = false, closed = false;
  Flag dragged = false;
  Flag control = false, shift = false, alt = false;
};

struct Taker {
  STRING::Hot name = "";
  Whole rank = TOOL;
  auto (*wants)(const Pull &pull) -> Flag = nullptr;
  void (*turn)(const Pull &pull) = nullptr;
  void (*drop)() = nullptr;
  auto (*asked)(const Pull &pull) -> Flag = nullptr;
};

auto offer(const Taker &taker) -> Flag;

auto drop() -> Flag;

auto feed(const Vector<VIEWPORT::Point> &places, Flag shift) -> Flag;

namespace GET {

struct Hover {
  Whole region = 0, document = 0;
  VIEWPORT::Point at;
  Flag over = false;
};

auto shown(Whole region) -> Flag;

auto taker() -> STRING::Hot;

auto rank() -> Whole;

auto hovered() -> Hover;

}  // namespace GET

}  // namespace PIXELS::VIEWS::PRESS
