// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "picture.enclosed.hpp"
#include "picture.runs.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

constexpr Whole NORTHWEST = 0;

auto framed(const Vector<Cell> &path) -> Window {
  Window frame{path.front(), path.front()};
  for (const Cell &cell : path) {
    frame.from.x = std::min(frame.from.x, cell.x);
    frame.from.y = std::min(frame.from.y, cell.y);
    frame.to.x = std::max(frame.to.x, cell.x);
    frame.to.y = std::max(frame.to.y, cell.y);
  }
  return {
    {frame.from.x - 1, frame.from.y - 1}, {frame.to.x + 2, frame.to.y + 2}};
}

auto walked(const Vector<Cell> &path, const Window &frame) -> Mask {
  const Size size{
    Whole(frame.to.x - frame.from.x), Whole(frame.to.y - frame.from.y)};
  Mask mask{size, {}};
  Vector<Run> runs;
  Vector<Whole> touched;
  for (const Cell &cell : path) runs.push_back({cell, 1});
  put(mask, runs, {-frame.from.x, -frame.from.y}, touched);
  return mask;
}

}  // namespace

auto PIXELS::PICTURE::ENCLOSED::begin(const Vector<Cell> &closed, Size size)
  -> Work {
  if (closed.empty()) return {.size = size};
  Work work{.size = size, .frame = ::framed(closed)};
  work.path = ::walked(closed, work.frame);
  work.outside = FLOOD::create(work.path.size, false);
  FLOOD::reach(work.outside, ::NORTHWEST, {1});
  return work;
}

auto PIXELS::PICTURE::ENCLOSED::turn(Work &work, Whole tiles) -> Flag {
  Rows open{};
  const auto beyond = [&](Whole tile) -> const Rows & {
    const Rows held = rows(work.path, tile);
    open = inside(work.path.size, tile);
    for (Whole y = 0; y < SIDE; ++y) open[y] &= ~held[y];
    return open;
  };
  return FLOOD::turn(work.outside, beyond, tiles);
}

auto PIXELS::PICTURE::ENCLOSED::done(const Work &work) -> Mask {
  const Cell from = work.frame.from;
  return shifted(rest(work.outside.found), from.x, from.y, work.size);
}

auto PIXELS::PICTURE::enclosed(const Vector<Cell> &closed, Size size) -> Mask {
  ENCLOSED::Work work = ENCLOSED::begin(closed, size);
  while (!ENCLOSED::turn(work, tiles(work.path.size))) continue;
  return ENCLOSED::done(work);
}
