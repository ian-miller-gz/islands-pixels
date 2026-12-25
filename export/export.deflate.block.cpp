// SPDX-License-Identifier: AGPL-3.0-or-later
#include <bit>
#include <utility>

#include "export.deflate.internal.hpp"

namespace {
using namespace PIXELS::EXPORT::DEFLATE;

constexpr Whole EIGHT = 8, BYTE = 0xFF, STOP = 256;
constexpr Whole LITERALS = 286, DISTANCES = 30, MOST = 15;
constexpr Whole DYNAMIC = 2, WAY = 2;

auto parted(Whole value, Whole steps) -> Part {
  if (value < Whole{2} << steps) return {value};
  const Whole bits = Whole(std::bit_width(value)) - steps - 1;
  return {
    (bits << steps) + (value >> bits), value & ((Whole{1} << bits) - 1), bits};
}

auto length(Whole length) -> Part {
  if (length == LONGEST) return {::LITERALS - 1};
  Part part = ::parted(length - LEAST, 2);
  part.symbol += ::STOP + 1;
  return part;
}

template <typename Plain, typename Matched>
void walked(const Vector<Word> &marks, Plain plain, Matched matched) {
  constexpr Word DISTANCE = (Word{1} << LENGTH) - 1;
  for (const Word mark : marks)
    if (mark < ::STOP)
      plain(Part{mark});
    else
      matched(::length(mark >> LENGTH), ::parted((mark & DISTANCE) - 1, 1));
}

}  // namespace

void PIXELS::EXPORT::DEFLATE::lay(Work &work, Whole value, Whole count) {
  work.bits |= value << work.count;
  work.count += count;
  while (work.count >= ::EIGHT) {
    work.made.push_back(std::bit_cast<Byte>(uint8_t(work.bits & ::BYTE)));
    work.bits >>= ::EIGHT;
    work.count -= ::EIGHT;
  }
}

void PIXELS::EXPORT::DEFLATE::lay(
  Work &work, const Code &code, const Part &part) {
  lay(work, code.codes[part.symbol], code.lengths[part.symbol]);
  lay(work, part.value, part.bits);
}

void PIXELS::EXPORT::DEFLATE::block(Work &work, Flag last) {
  Vector<Whole> marks(::LITERALS), reaches(::DISTANCES);
  marks[::STOP] = 1;
  ::walked(
    work.marks, [&](const Part &part) { ++marks[part.symbol]; },
    [&](const Part &length, const Part &distance) {
      ++marks[length.symbol];
      ++reaches[distance.symbol];
    });
  const Code literals = coded(std::move(marks), ::MOST);
  const Code distances = coded(std::move(reaches), ::MOST);
  lay(work, last ? 1 : 0, 1);
  lay(work, ::DYNAMIC, ::WAY);
  state(work, literals, distances);
  ::walked(
    work.marks, [&](const Part &part) { lay(work, literals, part); },
    [&](const Part &length, const Part &distance) {
      lay(work, literals, length);
      lay(work, distances, distance);
    });
  lay(work, literals, {::STOP});
  work.marks.clear();
}
