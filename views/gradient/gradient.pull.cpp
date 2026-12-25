// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "../../session.hpp"
#include "../../work.hpp"
#include "gradient.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GRADIENT::act;
using PRESS::Pull;
namespace COLOURS = SESSION::COLOURS;

auto wants(const Pull &pull) -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == GRADIENT::NAME &&
         !pull.alt && act().document == 0;
}

void begun(const Pull &pull) {
  const PICTURE::Cell at = VIEWPORT::cell(pull.from);
  act() = {
    .document = pull.document,
    .ends = {at, at},
    .graded = {at, at},
    .choice = GRADIENT::GET::choice(),
    .first = COLOURS::GET::first(),
    .second = COLOURS::GET::second()};
}

void turned(const Pull &pull) {
  if (pull.opened) ::begun(pull);
  if (act().document == 0) return;
  act().ends.to = VIEWPORT::cell(pull.to);
  act().released = pull.closed;
}

auto waits() -> Flag { return act().document != 0 && act().released; }

const Flag filed = PRESS::offer(
                     {.name = GRADIENT::NAME,
                      .rank = PRESS::TOOL,
                      .wants = ::wants,
                      .turn = ::turned,
                      .drop = [] { static_cast<void>(GRADIENT::drop()); }}) &&
                   STEPS::offer(
                     STEPS::Step{
                       .name = GRADIENT::NAME,
                       .rank = STEPS::PULL,
                       .escape = [] { return ::waits() && GRADIENT::drop(); },
                       .stands = ::waits});

}  // namespace

auto PIXELS::VIEWS::GRADIENT::act() -> Act & {
  static Act one;
  return one;
}

auto PIXELS::VIEWS::GRADIENT::drop() -> Flag {
  const Act last = std::exchange(act(), {});
  if (last.search) static_cast<void>(WORK::ACTS::halt(last.document));
  if (last.opened) DRAFT::drop();
  return last.document != 0;
}
