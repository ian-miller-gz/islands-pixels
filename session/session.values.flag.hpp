// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "session.values.hpp"

namespace PIXELS::SESSION::VALUES {

constexpr STRING::Hot YES = "yes", NO = "no";

constexpr auto affirmed(Flag on) -> STRING::Hot { return on ? YES : NO; }

template <auto Get, auto Set>
auto flagged(STRING::Hot key, Flag first) -> Row {
  return {
    .key = key,
    .first = affirmed(first),
    .whose = SETTING,
    .get = [](Whole) -> String { return affirmed(Get()); },
    .set =
      [](Whole, const String &value) {
        if (value != YES && value != NO) return false;
        Set(value == YES);
        return true;
      }};
}

}  // namespace PIXELS::SESSION::VALUES
