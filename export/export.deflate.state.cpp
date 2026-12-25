// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "export.deflate.internal.hpp"

namespace {
using namespace PIXELS::EXPORT::DEFLATE;

constexpr Whole AGAIN = 16, CLEAR = 17, CLEARED = 18, SYMBOLS = 19;
constexpr Whole MOST = 7, MIDDLE = 8, TOLD = 3;
constexpr Whole LITERALS = 257, DISTANCES = 1, PLACES = 4, FIVE = 5, FOUR = 4;

struct Run {
  Whole symbol = 0, least = 0, most = 0, bits = 0;
};
constexpr Run LONG{::CLEARED, 11, 138, 7}, SHORT{::CLEAR, 3, 10, 3},
  SAME{::AGAIN, 3, 6, 2};

void taken(Vector<Part> &parts, const Run &kind, Whole &count) {
  while (count >= kind.least) {
    const Whole part = std::min(count, kind.most);
    parts.push_back({kind.symbol, part - kind.least, kind.bits});
    count -= part;
  }
}

void ran(Vector<Part> &parts, Whole length, Whole count) {
  if (length == 0) {
    ::taken(parts, ::LONG, count);
    ::taken(parts, ::SHORT, count);
  } else {
    parts.push_back({length});
    ::taken(parts, ::SAME, --count);
  }
  parts.insert(parts.end(), count, Part{length});
}

auto runs(const Vector<Whole> &lengths) -> Vector<Part> {
  Vector<Part> parts;
  for (Whole at = 0; at < lengths.size();) {
    Whole end = at;
    while (end < lengths.size() && lengths[end] == lengths[at]) ++end;
    ::ran(parts, lengths[at], end - at);
    at = end;
  }
  return parts;
}

auto standing(const Vector<Whole> &lengths, Whole least) -> Whole {
  Whole count = lengths.size();
  while (count > least && lengths[count - 1] == 0) --count;
  return count;
}

auto told(Whole place) -> Whole {
  if (place < ::TOLD) return ::AGAIN + place;
  if (place == ::TOLD) return 0;
  const Whole step = place - ::TOLD;
  return step % 2 == 0 ? ::MIDDLE - step / 2 : ::MIDDLE + step / 2;
}

auto places(const Code &code) -> Whole {
  Whole places = ::SYMBOLS;
  while (places > ::PLACES && code.lengths[::told(places - 1)] == 0) --places;
  return places;
}

}  // namespace

void PIXELS::EXPORT::DEFLATE::state(
  Work &work, const Code &literals, const Code &distances) {
  Vector<Whole> both = literals.lengths, reaches = distances.lengths;
  both.resize(::standing(both, ::LITERALS));
  reaches.resize(::standing(reaches, ::DISTANCES));
  lay(work, both.size() - ::LITERALS, ::FIVE);
  lay(work, reaches.size() - ::DISTANCES, ::FIVE);
  both.insert(both.end(), reaches.begin(), reaches.end());
  const Vector<Part> parts = ::runs(both);
  Vector<Whole> counts(::SYMBOLS);
  for (const Part &part : parts) ++counts[part.symbol];
  const Code code = coded(std::move(counts), ::MOST);
  const Whole places = ::places(code);
  lay(work, places - ::PLACES, ::FOUR);
  for (Whole place = 0; place < places; ++place)
    lay(work, code.lengths[::told(place)], ::TOLD);
  for (const Part &part : parts) lay(work, code, part);
}
