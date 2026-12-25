// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.quantize.grid.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT::QUANTIZE;
using PALETTE::OKLAB::Lab;

struct Axis {
  Float from = 0.0f, to = 0.0f;
  Whole boxes = 1;
};
constexpr Axis L = {0.0f, 1.0f, 32}, A = {-0.24f, 0.28f, 16};
constexpr Axis B = {-0.32f, 0.20f, 16};

constexpr Float SLACK = 1e-6f;

struct Reach {
  Float least = 0.0f, most = 0.0f;
};

auto step(const Axis &axis) -> Float {
  return (axis.to - axis.from) / Float(axis.boxes);
}

auto place(const Axis &axis, Float value) -> Whole {
  const Integer at = Integer((value - axis.from) / ::step(axis));
  return Whole(std::clamp<Integer>(at, 0, Integer(axis.boxes) - 1));
}

void add(Reach &reach, const Axis &axis, Whole box, Float value) {
  const Float from = axis.from + Float(box) * ::step(axis);
  const Float to = from + ::step(axis);
  const Float least = std::max({from - value, value - to, 0.0f});
  const Float most = std::max(std::abs(value - from), std::abs(to - value));
  reach.least += least * least;
  reach.most += most * most;
}

auto filled(const Vector<Lab> &labs, Whole l, Whole a, Whole b)
  -> Vector<PALETTE::Channel> {
  Vector<Reach> reaches(labs.size());
  Float bound = std::numeric_limits<Float>::max();
  for (Whole at = 0; at < labs.size(); ++at) {
    ::add(reaches[at], ::L, l, labs[at].l);
    ::add(reaches[at], ::A, a, labs[at].a);
    ::add(reaches[at], ::B, b, labs[at].b);
    bound = std::min(bound, reaches[at].most);
  }
  Vector<PALETTE::Channel> near;
  for (Whole at = 0; at < labs.size(); ++at)
    if (reaches[at].least <= bound + ::SLACK)
      near.push_back(PALETTE::Channel(at));
  return near;
}

}  // namespace

auto PIXELS::CONVERT::QUANTIZE::grid(Vector<Lab> labs) -> Grid {
  return {std::move(labs), {}};
}

auto PIXELS::CONVERT::QUANTIZE::nearest(Grid &grid, const Lab &lab) -> Whole {
  const Whole l = ::place(::L, lab.l), a = ::place(::A, lab.a);
  const Whole b = ::place(::B, lab.b);
  if (grid.boxes.empty()) grid.boxes.resize(::L.boxes * ::A.boxes * ::B.boxes);
  auto &box = grid.boxes[(l * ::A.boxes + a) * ::B.boxes + b];
  if (box.empty()) box = ::filled(grid.labs, l, a, b);
  Whole found = box.front();
  Float least = std::numeric_limits<Float>::max();
  for (const PALETTE::Channel at : box) {
    const Float apart = PALETTE::OKLAB::apart(grid.labs[at], lab);
    const Flag nearer = apart < least;
    found = nearer ? at : found;
    least = nearer ? apart : least;
  }
  return found;
}
