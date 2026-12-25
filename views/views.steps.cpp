// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <tuple>

#include "views.steps.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS::STEPS;
using Act = auto (*)() -> Flag;

Walk walk;

auto filed() -> Vector<Step> & {
  static Vector<Step> rows;
  return rows;
}

auto asked(Act act) -> Flag { return act != nullptr && act(); }

auto handed(const Step &step) -> Flag {
  return step.rank == PULL || step.rank == ACT;
}

}  // namespace

auto PIXELS::VIEWS::STEPS::offer(const Step &step) -> Flag {
  ::filed().push_back(step);
  std::ranges::sort(::filed(), {}, [](const Step &one) {
    return std::tuple(one.rank, std::string_view(one.name));
  });
  return true;
}

auto PIXELS::VIEWS::STEPS::offer(const Walk &walk) -> Flag {
  ::walk = walk;
  return true;
}

void PIXELS::VIEWS::STEPS::escape() {
  static_cast<void>(std::ranges::any_of(
    ::filed(), [](const Step &step) { return ::asked(step.escape); }));
}

void PIXELS::VIEWS::STEPS::enter() {
  static_cast<void>(std::ranges::any_of(
    ::filed(), [](const Step &step) { return ::asked(step.enter); }));
}

void PIXELS::VIEWS::STEPS::undo() {
  const Flag dropped = std::ranges::any_of(::filed(), [](const Step &step) {
    return ::handed(step) && ::asked(step.escape);
  });
  if (!dropped) static_cast<void>(::asked(::walk.undo));
}

void PIXELS::VIEWS::STEPS::redo() {
  if (!GET::standing()) static_cast<void>(::asked(::walk.redo));
}

auto PIXELS::VIEWS::STEPS::GET::standing() -> Flag {
  return std::ranges::any_of(::filed(), [](const Step &step) {
    return ::handed(step) && ::asked(step.stands);
  });
}

auto PIXELS::VIEWS::STEPS::GET::undoable() -> Flag {
  return standing() || ::asked(::walk.undoable);
}

auto PIXELS::VIEWS::STEPS::GET::redoable() -> Flag {
  return !standing() && ::asked(::walk.redoable);
}
