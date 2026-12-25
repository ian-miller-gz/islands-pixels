// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "export.deflate.hpp"
#include "export.hpp"

namespace PIXELS::EXPORT::PNG {

constexpr Whole MOST = 32;
constexpr Whole WIDEST = 16384;

struct Look {
  PICTURE::Size size;
  Whole scale = 1;
  Vector<PICTURE::Colour> colours;
};

struct Work {
  Look look;
  DEFLATE::Work stream;
  Vector<Byte> packed;
  Vector<Byte> made;
};

auto most(PICTURE::Size size) -> Whole;

auto begin(const Look &look) -> Work;

void row(Work &work, const Vector<PICTURE::Colour> &row);

void end(Work &work);

auto ready(Work &work) -> Vector<Byte>;

}  // namespace PIXELS::EXPORT::PNG
