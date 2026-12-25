// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.tile.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::JOURNAL;

constexpr Whole SHORT = 3;
constexpr Whole REPEATED = 1;

auto repeated(const Byte *bytes, Whole count) -> Whole {
  return Whole(
    std::find_if(
      bytes, bytes + count, [bytes](Byte byte) { return byte != *bytes; }) -
    bytes);
}

void stretched(Bytes &out, const Byte *bytes, Whole count) {
  if (count == 0) return;
  BYTES::whole(out, count << 1);
  BYTES::raw(out, bytes, count);
}

}  // namespace

void PIXELS::JOURNAL::runs(Bytes &out, const Byte *bytes, Whole count) {
  Whole from = 0, at = 0;
  while (at < count) {
    const Whole run = ::repeated(bytes + at, count - at);
    if (run >= ::SHORT) {
      ::stretched(out, bytes + from, at - from);
      BYTES::whole(out, run << 1 | ::REPEATED);
      out.push_back(bytes[at]);
      from = at + run;
    }
    at += run;
  }
  ::stretched(out, bytes + from, count - from);
}

void PIXELS::JOURNAL::runs(BYTES::Body &body, Byte *bytes, Whole count) {
  while (count > 0) {
    const Whole token = BYTES::whole(body, 1 << 1, count << 1 | ::REPEATED);
    const Whole run = token >> 1;
    const Flag repeats = (token & ::REPEATED) != 0;
    const Byte *at = BYTES::raw(body, repeats ? 1 : run);
    if (!body.good) return;
    if (repeats)
      std::fill_n(bytes, run, *at);
    else
      std::copy_n(at, run, bytes);
    bytes += run;
    count -= run;
  }
}
