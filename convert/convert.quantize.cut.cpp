// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.quantize.internal.hpp"

namespace {
using namespace PIXELS::CONVERT::QUANTIZE;

auto held(const Sum &sum) -> Exact {
  return (sum.l * sum.l + sum.a * sum.a + sum.b * sum.b) / sum.count;
}

auto rest(const Sum &all, const Sum &part) -> Sum {
  return {
    all.l - part.l, all.a - part.a, all.b - part.b, all.count - part.count};
}

void tried(
  const Making &making, const Box &box, const Sum &all, Whole axis, Cut &best) {
  const Word *order = making.orders[axis].data() + box.from;
  const auto value = [&](Whole at) {
    return making.points[order[at]].lab.*AXES[axis];
  };
  Sum part;
  for (Whole at = 1; at < box.count; ++at) {
    add(part, making.points[order[at - 1]]);
    if (value(at - 1) == value(at)) continue;
    const Exact fall = ::held(part) + ::held(::rest(all, part)) - ::held(all);
    if (fall > best.fall) best = {axis, at, fall};
  }
}

}  // namespace

auto PIXELS::CONVERT::QUANTIZE::cut(const Making &making, const Box &box)
  -> Cut {
  Sum all;
  for (Whole at = box.from; at < box.from + box.count; ++at)
    add(all, making.points[making.orders.front()[at]]);
  Cut best;
  for (Whole axis = 0; axis < making.orders.size(); ++axis)
    ::tried(making, box, all, axis, best);
  return best;
}
