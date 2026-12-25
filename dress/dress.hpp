// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::DRESS {

enum Shade { LIGHT, DARK, UNKNOWN };

struct State {
  Flag own = false;
  Shade kept = LIGHT;
  Shade launcher = UNKNOWN;
  Shade worn = LIGHT;
  auto operator==(const State &) const -> Bool = default;
};

auto read(const String &text) -> Shade;

auto shaded(const String &name) -> Shade;

auto named(Shade shade) -> STRING::Hot;

auto opened(State state) -> State;

auto launched(State state, Shade said) -> State;

auto toggled(State state, Shade now) -> State;

auto chosen(State state, Shade shade) -> State;

auto followed(State state) -> State;

}  // namespace PIXELS::DRESS
