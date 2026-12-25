// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::EXPORT::DEFLATE {

struct Match {
  Whole length = 0, distance = 0;
};

struct Work {
  Vector<Byte> held;
  Whole start = 0;
  Whole at = 0;
  Vector<Word> newest, earlier;
  Match waiting;
  Flag known = false, ended = false;
  Vector<Word> marks;
  Vector<Byte> made;
  Whole bits = 0, count = 0;
  Whole low = 1, high = 0;
};

auto begin() -> Work;

void feed(Work &work, const Vector<Byte> &bytes);

void end(Work &work);

auto ready(Work &work) -> Vector<Byte>;

}  // namespace PIXELS::EXPORT::DEFLATE
