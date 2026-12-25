// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.search.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using SEARCH::Work;

auto near(Whole one, Whole other, Whole most) -> Flag {
  return std::max(one, other) - std::min(one, other) <= most;
}

auto matches(const Tile &tile, Colour pressed, Whole tolerance) -> Rows {
  const Whole most = tolerance * PALETTE::WHOLE;
  const auto like = [&](Colour one) {
    return ::near(one.alpha, pressed.alpha, tolerance) &&
           ::near(one.red * one.alpha, pressed.red * pressed.alpha, most) &&
           ::near(one.green * one.alpha, pressed.green * pressed.alpha, most) &&
           ::near(one.blue * one.alpha, pressed.blue * pressed.alpha, most);
  };
  if (!tile) return like({}) ? FULL : Rows{};
  Rows rows{};
  for (Whole place = 0; place < tile->size(); ++place)
    rows[place / SIDE] |= Row(like((*tile)[place])) << place % SIDE;
  return rows;
}

auto walled(const Work &work, Whole tile) -> Rows {
  Rows free = inside(work.size, tile);
  if (!work.wall) return free;
  const Rows wall = rows(*work.wall, tile);
  for (Whole y = 0; y < SIDE; ++y) free[y] &= wall[y];
  return free;
}

auto matched(const Work &work, const Tile &read, Rows free) -> Rows {
  const Rows like = ::matches(read, work.pressed, work.choice.tolerance);
  for (Whole y = 0; y < SIDE; ++y) free[y] &= like[y];
  return free;
}

auto opened(Work &work, Whole tile) -> const Rows & {
  const auto [open, first] = work.open.try_emplace(tile, Rows{});
  if (!first) return open->second;
  const Rows free = ::walled(work, tile);
  if (free != Rows{}) open->second = ::matched(work, work.reader(tile), free);
  return open->second;
}

void begun(Work &work, Whole first) {
  const Whole x = Whole(work.at.x) % SIDE, y = Whole(work.at.y) % SIDE;
  const Tile read = work.reader(first);
  work.begun = true;
  work.pressed = read ? (*read)[y * SIDE + x] : Colour{};
  work.open.emplace(first, ::matched(work, read, ::walled(work, first)));
  Rows seeds{};
  seeds[y] = Row{1} << x;
  FLOOD::reach(work.flood, first, seeds);
}

}  // namespace

auto PIXELS::PICTURE::SEARCH::begin(
  Size size, Reader reader, Cell at, const Choice &choice, Selection wall)
  -> Work {
  Work work;
  work.size = size;
  work.reader = std::move(reader);
  work.at = at;
  work.choice = choice;
  work.wall = std::move(wall);
  work.flood = FLOOD::create(size, choice.corners);
  return work;
}

auto PIXELS::PICTURE::SEARCH::turn(Work &work, Whole tiles) -> Flag {
  const Whole first = seat(work.size, work.at);
  if (first == NONE || (work.wall && !chosen(*work.wall, work.at))) return true;
  if (!work.begun) ::begun(work, first);
  const auto open = [&work](Whole tile) -> const Rows & {
    return ::opened(work, tile);
  };
  if (!work.choice.every) return FLOOD::turn(work.flood, open, tiles);
  const Whole last = PICTURE::tiles(work.size);
  for (; tiles > 0 && work.next < last; --tiles, ++work.next)
    put(work.flood.found, work.next, open(work.next));
  return work.next == last;
}

auto PIXELS::PICTURE::SEARCH::done(Work &work) -> Mask {
  return std::move(work.flood.found);
}
