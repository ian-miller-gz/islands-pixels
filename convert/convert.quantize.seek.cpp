// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <limits>

#include "../palette.hpp"
#include "convert.quantize.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using namespace PIXELS::CONVERT::QUANTIZE;
using namespace PIXELS::PALETTE::OKLAB;

constexpr Float SLACK = 1e-5f;
constexpr Whole WORTH = 4096;

struct Waiting {
  std::array<Whole, LANES> points{};
  Whole count = 0;
};

struct Found {
  std::array<Word, LANES> places{};
  Lane least{}, next{};
};

void tried(const Lab &centre, Word place, const Labs &labs, Found &found) {
  auto &[places, least, next] = found;
  for (Whole lane = 0; lane < LANES; ++lane) {
    const Float apart =
      PALETTE::OKLAB::apart(centre, {labs.l[lane], labs.a[lane], labs.b[lane]});
    const Flag nearer = apart < least[lane];
    const Float farther = nearer ? least[lane] : apart;
    places[lane] = nearer ? place : places[lane];
    least[lane] = nearer ? apart : least[lane];
    next[lane] = farther < next[lane] ? farther : next[lane];
  }
}

void search(Making &making, Waiting &waiting) {
  Labs labs;
  for (Whole lane = 0; lane < waiting.count; ++lane) {
    const Lab &lab = making.points[waiting.points[lane]].lab;
    labs.l[lane] = lab.l;
    labs.a[lane] = lab.a;
    labs.b[lane] = lab.b;
  }
  Found found;
  found.least.fill(std::numeric_limits<Float>::max());
  found.next = found.least;
  for (Whole at = 0; at < making.centres.size(); ++at)
    ::tried(making.centres[at], Word(at), labs, found);
  for (Whole lane = 0; lane < waiting.count; ++lane)
    making.nears[waiting.points[lane]] = {
      found.places[lane], found.least[lane],
      std::sqrt(found.next[lane]) - ::SLACK};
  waiting.count = 0;
}

void sought(Making &making, Whole from, Whole to) {
  ::Waiting waiting;
  for (Whole at = from; at < to; ++at) {
    auto &[place, apart, other] = making.nears[at];
    other -= making.strayed;
    apart = PALETTE::OKLAB::apart(making.points[at].lab, making.centres[place]);
    if (other > 0.0f && apart < other * other) continue;
    waiting.points[waiting.count++] = at;
    if (waiting.count == LANES) ::search(making, waiting);
  }
  if (waiting.count != 0) ::search(making, waiting);
}

}  // namespace

auto PIXELS::CONVERT::QUANTIZE::seek(Making &making, const Share &share)
  -> Flag {
  const Whole count = making.points.size();
  making.nears.resize(count);
  const Whole some = parts(count, ::WORTH);
  const Flag made = share(some, [&](Whole part) {
    ::sought(making, part * count / some, (part + 1) * count / some);
    return true;
  });
  if (made) making.strayed = 0.0f;
  return made;
}
