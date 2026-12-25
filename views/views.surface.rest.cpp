// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <functional>

#include "views.surface.worker.hpp"

namespace {
constexpr Whole LOT = 16;
}  // namespace

auto PIXELS::VIEWS::SURFACE::rest() -> Task {
  Vector<Screen> &kept = screens();
  std::ranges::sort(kept, std::ranges::greater{}, &Screen::seen);
  for (const Screen &screen : kept) {
    if (pace(screen.document).live != 0) continue;
    Task task{screen.stamp, screen.version, {}, screen.laid, {}, {}};
    const Whole count = screen.tiles.size();
    for (Whole tile = 0; tile < count && task.tiles.size() < ::LOT; ++tile)
      if (const State &state = screen.tiles[tile];
          !state.rough && owed(state, {}))
        task.tiles.push_back(tile);
    if (!task.tiles.empty()) return task;
  }
  return {};
}
