// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdint>

#include "composite.halves.hpp"
#include "composite.halves.solid.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

using Total = std::uint32_t;

constexpr double LOST = 1e-9;

struct Sum {
  Total red = 0, green = 0, blue = 0, alpha = 0, count = 0;
};
using Sums = Vector<Sum>;

void add(Sum &sum, const Colour &one) {
  const Total alpha = one.alpha;
  sum.red += alpha * one.red;
  sum.green += alpha * one.green;
  sum.blue += alpha * one.blue;
  sum.alpha += alpha;
  ++sum.count;
}

void add(Sum &sum, const Sum &one) {
  sum.red += one.red;
  sum.green += one.green;
  sum.blue += one.blue;
  sum.alpha += one.alpha;
  sum.count += one.count;
}

template <typename Part>
auto summed(const Part *one, Whole side) -> Sum {
  Sum sum;
  for (const Part *part : {one, one + 1, one + side, one + side + 1})
    ::add(sum, *part);
  return sum;
}

template <typename Part>
auto halved(const Part *parts, Whole side, Size inside) -> Sums {
  Sums sums(side / 2 * (side / 2));
  const Size whole{inside.w / 2, inside.h / 2};
  for (Whole y = 0; y < whole.h; ++y)
    for (Whole x = 0; x < whole.w; ++x)
      sums[y * (side / 2) + x] = ::summed(parts + 2 * (y * side + x), side);
  for (Whole y = 0; y < inside.h; ++y)
    for (Whole x = y < 2 * whole.h ? 2 * whole.w : 0; x < inside.w; ++x)
      ::add(sums[y / 2 * (side / 2) + x / 2], parts[y * side + x]);
  return sums;
}

auto rounded(Total value, Total by) -> Channel {
  return Channel((value + by / 2) / by);
}

auto mean(const Sum &sum) -> Colour {
  const Channel alpha = sum.count == 0 ? 0 : ::rounded(sum.alpha, sum.count);
  if (alpha == 0) return {};
  const double part = 1.0 / sum.alpha;
  const auto channel = [&](Total value) {
    return Channel(double(value + sum.alpha / 2) * part + LOST);
  };
  return {channel(sum.red), channel(sum.green), channel(sum.blue), alpha};
}

}  // namespace

auto PIXELS::COMPOSITE::halves(const Tile &tile, Size inside, Whole times)
  -> Halves {
  if (covering(tile, inside)) return solid(*tile, times);
  Halves halves;
  Sums sums;
  if (tile) sums = ::halved(tile->data(), SIDE, inside);
  for (Whole time = 0, side = SIDE / 2; time < times; ++time, side /= 2) {
    Vector<Colour> &picture = halves.pictures[time];
    picture.resize(side * side);
    if (!tile) continue;
    std::ranges::transform(sums, picture.begin(), ::mean);
    if (time + 1 < times) sums = ::halved(sums.data(), side, {side, side});
  }
  return halves;
}

auto PIXELS::COMPOSITE::halved(Size size, Whole times) -> Size {
  const Whole block = Whole{1} << times;
  return {(size.w + block - 1) / block, (size.h + block - 1) / block};
}
