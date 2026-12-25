// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../cartridge.hpp"
#include "../picture.hpp"

namespace PIXELS::VIEWPORT {

struct Point {
  Float x = 0.0f, y = 0.0f;
  auto operator==(const Point &) const -> Flag = default;
};

struct Span {
  Float w = 0.0f, h = 0.0f;
};

using Size = PICTURE::Size;
using Cell = PICTURE::Cell;

struct Window {
  Point from, to;
};

struct Step {
  Whole up = 1, down = 1;
  auto operator==(const Step &) const -> Flag = default;
};

constexpr Step STEPS[] = {{1, 16}, {1, 8}, {1, 4}, {1, 2}, {1},  {2},
                          {3},     {4},    {6},    {8},    {12}, {16},
                          {24},    {32},   {48},   {64}};

struct Stand {
  Whole step = 0;
  Point middle;
  Flag fitted = true;
  auto operator==(const Stand &) const -> Flag = default;
};

auto scale(Whole step) -> Float;

auto halves(Whole step) -> Whole;

auto stepped(Whole step, Integer turns) -> Whole;

constexpr Float NOTCH = 48.0f;

auto notched(Float &sum, Float turn) -> Integer;

auto placed(const Step &step) -> Whole;

auto fit(Size picture, Span screen) -> Whole;

auto pan(const Stand &stand, Span screen) -> Point;

auto middle(Point pan, Span screen, Whole step) -> Point;

auto about(const Stand &stand, Point at, Whole step) -> Stand;

auto settled(Point pan, Point corner, Whole step) -> Point;

auto walled(Point middle, Size picture) -> Point;

auto cell(Point at) -> Cell;

auto inside(Cell cell, Size picture) -> Flag;

auto whole(const Window &window, Size picture) -> PICTURE::Window;

}  // namespace PIXELS::VIEWPORT
