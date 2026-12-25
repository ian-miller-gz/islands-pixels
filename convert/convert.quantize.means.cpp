// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include "convert.quantize.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT::QUANTIZE;
namespace OKLAB = PALETTE::OKLAB;

constexpr Exact LITTLE = 0.001;

void moved(Making &making, const Vector<Sum> &sums) {
  making.worn.assign(sums.size(), false);
  for (Whole at = 0; at < sums.size(); ++at) {
    if (sums[at].count == 0) continue;
    const OKLAB::Lab before = std::exchange(making.centres[at], mean(sums[at]));
    making.strayed = std::max(
      making.strayed, std::sqrt(OKLAB::apart(before, making.centres[at])));
    making.worn[at] = true;
  }
}

}  // namespace

auto PIXELS::CONVERT::QUANTIZE::settled(Making &making, const Share &share)
  -> Flag {
  Vector<Sum> sums(making.centres.size());
  Exact error = 0;
  if (!seek(making, share)) return false;
  for (Whole at = 0; at < making.points.size(); ++at) {
    const auto &[place, apart, other] = making.nears[at];
    add(sums[place], making.points[at]);
    error += making.points[at].count * Exact(apart);
  }
  ::moved(making, sums);
  const Exact before = std::exchange(making.error, error);
  const Flag first = making.round++ == 0;
  return making.round == ROUNDS ||
         (!first && before - error <= before * ::LITTLE);
}

auto PIXELS::CONVERT::QUANTIZE::served(Making &making, const Share &share)
  -> Flag {
  Float worst = 0.0f;
  OKLAB::Lab last;
  if (!seek(making, share)) return false;
  for (Whole at = 0; at < making.points.size(); ++at) {
    if (making.nears[at].apart <= worst) continue;
    worst = making.nears[at].apart;
    last = making.points[at].lab;
  }
  if (worst > 0.0f) making.centres.push_back(last);
  making.nears.clear();
  making.round = 0;
  return true;
}
