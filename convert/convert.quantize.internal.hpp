// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.quantize.hpp"

namespace PIXELS::CONVERT::QUANTIZE {

constexpr Float PALETTE::OKLAB::Lab::*AXES[] = {
  &PALETTE::OKLAB::Lab::l, &PALETTE::OKLAB::Lab::a, &PALETTE::OKLAB::Lab::b};

struct Sum {
  Exact l = 0, a = 0, b = 0, count = 0;
};

inline void add(Sum &sum, const Point &point) {
  sum.l += point.count * Exact(point.lab.l);
  sum.a += point.count * Exact(point.lab.a);
  sum.b += point.count * Exact(point.lab.b);
  sum.count += point.count;
}

inline auto mean(const Sum &sum) -> PALETTE::OKLAB::Lab {
  return {
    Float(sum.l / sum.count), Float(sum.a / sum.count),
    Float(sum.b / sum.count)};
}

auto cut(const Making &making, const Box &box) -> Cut;

auto ordered(const Vector<Float> &values) -> Vector<Word>;

void box(Making &making);

auto seek(Making &making, const Share &share) -> Flag;

auto split(Making &making, const Share &share) -> Flag;
auto settled(Making &making, const Share &share) -> Flag;
auto served(Making &making, const Share &share) -> Flag;

}  // namespace PIXELS::CONVERT::QUANTIZE
