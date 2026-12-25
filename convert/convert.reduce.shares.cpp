// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "convert.reduce.internal.hpp"

auto PIXELS::CONVERT::REDUCE::shares(Whole source, Whole made) -> Vector<Span> {
  Vector<Span> spans;
  for (Whole at = 0; at < made; ++at) {
    const Whole begin = at * source, end = begin + source;
    const Whole from = begin / made, last = (end - 1) / made;
    const Whole first = std::min((from + 1) * made, end) - begin;
    spans.push_back(
      {from, last - from + 1, first, made,
       last == from ? 0 : end - last * made});
  }
  return spans;
}

auto PIXELS::CONVERT::REDUCE::blocks(Whole source, Whole by) -> Vector<Span> {
  Vector<Span> spans;
  for (Whole from = 0; from < source; from += by)
    spans.push_back({from, std::min(by, source - from), 1, 1, 1});
  return spans;
}

auto PIXELS::CONVERT::REDUCE::share(const Span &span, Whole place) -> Whole {
  if (place == span.from) return span.first;
  return place + 1 == span.from + span.count ? span.last : span.middle;
}

auto PIXELS::CONVERT::REDUCE::total(const Span &span) -> Whole {
  if (span.count == 1) return span.first;
  return span.first + span.middle * (span.count - 2) + span.last;
}
