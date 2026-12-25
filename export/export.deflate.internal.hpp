// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "export.deflate.hpp"

namespace PIXELS::EXPORT::DEFLATE {

constexpr Whole LEAST = 3, LONGEST = 258;
constexpr Whole WINDOW = 32768;
constexpr Whole LENGTH = 16;

auto match(const Work &work, Whole at) -> Match;

void enter(Work &work, Whole at);

void lay(Work &work, Whole value, Whole count);

void block(Work &work, Flag last);

auto lengths(const Vector<Whole> &counts, Whole most) -> Vector<Whole>;

auto codes(const Vector<Whole> &lengths) -> Vector<Whole>;

struct Part {
  Whole symbol = 0, value = 0, bits = 0;
};

struct Code {
  Vector<Whole> lengths, codes;
};

auto coded(Vector<Whole> counts, Whole most) -> Code;

void lay(Work &work, const Code &code, const Part &part);

void state(Work &work, const Code &literals, const Code &distances);

}  // namespace PIXELS::EXPORT::DEFLATE
