// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.reduce.summed.hpp"

namespace PIXELS::CONVERT::REDUCE {

inline auto row(const Pass &pass, const Work &work) -> const PICTURE::Colour * {
  return work.source->pixels.data() + pass.read * work.source->w;
}

template <typename Summer>
void gather(Pass &pass, const Work &work, Whole down, const Summer &summed) {
  const PICTURE::Colour *pixels = row(pass, work);
  for (Whole at = 0; at < pass.sums.size(); ++at) {
    const auto &[from, count, first, middle, last] = work.across[at];
    const PICTURE::Colour *own = pixels + from;
    Sum sum;
    add(sum, summed(at, own, 1), first);
    if (count > 2) add(sum, summed(at, own + 1, count - 2), middle);
    if (count > 1) add(sum, summed(at, own + count - 1, 1), last);
    add(pass.sums[at], sum, down);
  }
}

template <typename Lay, typename Close>
void read(Work &work, Pass &pass, const Lay &lay, const Close &close) {
  if (pass.sums.empty()) pass.sums.resize(work.across.size());
  while (!finished(pass) && pass.down[pass.made].from <= pass.read) {
    const Span &span = pass.down[pass.made];
    lay(pass.made, share(span, pass.read));
    if (pass.read + 1 < span.from + span.count) break;
    close(pass.made);
    pass.sums.assign(pass.sums.size(), {});
    ++pass.made;
  }
  ++pass.read;
}

}  // namespace PIXELS::CONVERT::REDUCE
