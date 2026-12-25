// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "export.deflate.internal.hpp"

namespace {
using namespace PIXELS::EXPORT::DEFLATE;

constexpr Whole STEPS = 128;
constexpr Word SPREAD = 0x9E3779B1, DROPPED = 17, EIGHT = 8;

auto sorted(const Byte *bytes) -> Whole {
  Word three = 0;
  for (Whole each = 0; each < LEAST; ++each)
    three = three << ::EIGHT | static_cast<unsigned char>(bytes[each]);
  return three * ::SPREAD >> ::DROPPED;
}

auto equal(const Byte *one, const Byte *two, Whole most) -> Whole {
  Whole length = 0;
  while (length < most && one[length] == two[length]) ++length;
  return length;
}

auto left(const Work &work, Whole at) -> Whole {
  const Whole end = work.start + work.held.size();
  return at < end ? end - at : 0;
}

}  // namespace

auto PIXELS::EXPORT::DEFLATE::match(const Work &work, Whole at) -> Match {
  const Whole most = std::min(LONGEST, ::left(work, at));
  if (most < LEAST) return {};
  const Byte *here = work.held.data() + (at - work.start);
  Match best{LEAST - 1, 0};
  Whole place = work.newest[::sorted(here)];
  for (Whole step = 0; step < ::STEPS && place != 0; ++step) {
    const Whole distance = at + 1 - place;
    if (distance > WINDOW) break;
    const Byte *there = here - distance;
    if (there[best.length] == here[best.length])
      if (const Whole length = ::equal(there, here, most); length > best.length)
        best = {length, distance};
    if (best.length == most) break;
    const Whole before = work.earlier[(place - 1) % WINDOW];
    place = before < place ? before : 0;
  }
  return best.distance == 0 ? Match{} : best;
}

void PIXELS::EXPORT::DEFLATE::enter(Work &work, Whole at) {
  if (::left(work, at) < LEAST) return;
  Word &newest = work.newest[::sorted(&work.held[at - work.start])];
  work.earlier[at % WINDOW] = newest;
  newest = Word(at + 1);
}
