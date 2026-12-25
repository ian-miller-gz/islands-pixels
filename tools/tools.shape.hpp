// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::TOOLS::SHAPE {

constexpr Integer FAR = 16383;

struct Rule {
  Flag even = false;
  Flag centred = false;
  auto operator==(const Rule &) const -> Flag = default;
};

struct Box {
  Integer x = 0, y = 0;
  Whole w = 1, h = 1;
  auto operator==(const Box &) const -> Flag = default;
};

struct Pen {
  Whole size = 1;
  Flag filled = false;
};

struct Line {
  PICTURE::Cell from, to;
  Rule rule;
  Whole size = 1;
};

struct Rectangle {
  Box box;
  Pen pen;
};

struct Ellipse {
  Box box;
  Pen pen;
};

auto box(PICTURE::Cell from, PICTURE::Cell to, Rule rule) -> Box;

auto cells(const Line &line) -> Vector<PICTURE::Cell>;

auto extent(const Line &line) -> Box;

auto mask(const Line &line, PICTURE::Size size) -> PICTURE::Mask;

auto mask(const Rectangle &rectangle, PICTURE::Size size) -> PICTURE::Mask;

auto mask(const Ellipse &ellipse, PICTURE::Size size) -> PICTURE::Mask;

}  // namespace PIXELS::TOOLS::SHAPE
