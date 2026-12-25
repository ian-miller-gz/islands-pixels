// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "picture.edit.hpp"

namespace PIXELS::PICTURE::FRAME {

constexpr Whole MOST = PICTURE::MOST;
constexpr Integer FAR = Integer(MOST) - 1;

struct Frame {
  Integer x = 0, y = 0;
  Whole w = 1, h = 1;

  auto operator==(const Frame &) const -> Flag = default;
};

struct Place {
  Whole across = 1, down = 1;

  auto operator==(const Place &) const -> Flag = default;
};

struct Side {
  Integer across = 0, down = 0;

  auto operator==(const Side &) const -> Flag = default;
};

auto whole(const Picture &picture) -> Frame;
auto framed(const Window &box) -> Frame;
auto placed(const Frame &from, Whole w, Whole h, Place place) -> Frame;

auto pulled(const Frame &from, Side side, Integer x, Integer y) -> Frame;
auto drawn(Cell from, Cell to) -> Frame;

auto content(const Picture &picture, Frame &frame) -> Flag;

struct Work {
  Picture before, after;
  Frame frame;
  Whole layer = 0, next = 0;
  Vector<Patch> patches;
  Edit edit;
};

auto begin(const Picture &picture, const Frame &frame) -> Work;
auto turn(Work &work, Whole tiles) -> Flag;
auto done(Work &work) -> Edit;

}  // namespace PIXELS::PICTURE::FRAME
