// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <utility>

#include "views.frame.hpp"
#include "views.surface.worker.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SURFACE::Screen;
using SURFACE::Task;

constexpr STRING::Hot NAME = "surface";
WORK::Desk desk{true};
Task wanted, viewed;

auto turned(Task &task) -> Flag {
  if (task.rows.size() < task.tiles.size()) {
    const Whole tile = task.tiles[task.rows.size()];
    task.rows.push_back(
      SURFACE::made(
        task.picture.size, tile, COMPOSITE::tile(task.picture, tile),
        task.span));
  }
  return task.rows.size() == task.tiles.size();
}

void landed(const Task &task) {
  ::viewed = {};
  Screen *screen = SURFACE::found(task.stamp);
  if (screen == nullptr) return;
  SURFACE::count(
    task.rows.size(),
    SURFACE::write(*screen, task.rows, task.span, task.version));
  if (task.span.count == 1)
    SURFACE::told().late =
      std::max(SURFACE::told().late, screen->version - task.version);
}

void handed(Task task) {
  if (task.tiles.empty()) return;
  const auto held = std::make_shared<Task>(std::move(task));
  WORK::ask(
    ::desk, {.turn = [held] { return ::turned(*held); },
             .land = [held] { ::landed(*held); },
             .drop = [] {}});
}

void asked() {
  Task task = std::exchange(::wanted, {});
  if (task.tiles.empty())
    return WORK::GET::busy(::desk) ? void() : ::handed(SURFACE::rest());
  if (::viewed.stamp == task.stamp && ::viewed.span.from == task.span.from)
    return;
  ::viewed.stamp = task.stamp;
  ::viewed.span = task.span;
  ::handed(std::move(task));
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = HEAD, .turn = [] { WORK::turn(::desk); }}) &&
  VIEWS::offer(Turn{.name = ::NAME, .stage = AFTER, .turn = ::asked});

}  // namespace

void PIXELS::VIEWS::SURFACE::ask(
  const Screen &screen, Vector<Whole> tiles, Whole level) {
  if (!::wanted.tiles.empty()) return;
  ::wanted = {screen.stamp, screen.version,   {level, 1},
              screen.laid,  std::move(tiles), {}};
}

void PIXELS::VIEWS::SURFACE::join() {
  WORK::close(::desk);
  ::wanted = ::viewed = {};
}
