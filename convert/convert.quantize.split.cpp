// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "convert.quantize.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT::QUANTIZE;

void divide(Making &making, Box &box) {
  const auto [axis, before, fall] = box.cut;
  Vector<Flag> high(making.points.size());
  for (Whole at = before; at < box.count; ++at)
    high[making.orders[axis][box.from + at]] = true;
  Vector<Word> parted(box.count);
  for (Vector<Word> &order : making.orders) {
    std::array<Whole, 2> next = {0, before};
    for (Whole at = 0; at < box.count; ++at) {
      const Word point = order[box.from + at];
      parted[next[high[point]]++] = point;
    }
    std::ranges::copy(parted, order.begin() + std::ptrdiff_t(box.from));
  }
  Box other{box.from + before, box.count - before, {}};
  box.count = before;
  box.cut = cut(making, box);
  other.cut = cut(making, other);
  making.boxes.push_back(other);
}

void centred(Making &making) {
  for (const Box &box : making.boxes) {
    Sum sum;
    for (Whole at = box.from; at < box.from + box.count; ++at)
      add(sum, making.points[making.orders.front()[at]]);
    making.centres.push_back(mean(sum));
  }
}

}  // namespace

void PIXELS::CONVERT::QUANTIZE::box(Making &making) {
  for (Whole axis = 0; axis < making.orders.size(); ++axis) {
    Vector<Float> values;
    for (const Point &point : making.points)
      values.push_back(point.lab.*AXES[axis]);
    making.orders[axis] = ordered(values);
  }
  Box whole{0, making.points.size(), {}};
  whole.cut = cut(making, whole);
  making.boxes = {whole};
}

auto PIXELS::CONVERT::QUANTIZE::split(Making &making, const Share &) -> Flag {
  const auto widest = std::ranges::max_element(
    making.boxes, {}, [](const Box &box) { return box.cut.fall; });
  if (making.boxes.size() + 1 < making.count && widest->cut.fall > 0) {
    ::divide(making, *widest);
    return false;
  }
  ::centred(making);
  return true;
}
