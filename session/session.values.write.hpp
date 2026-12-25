// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../disk.hpp"
#include "session.lines.hpp"
#include "session.values.hpp"

namespace PIXELS::SESSION::VALUES {

constexpr Whole MOST = Whole{1} << 20;

struct Known {
  Map<String, String> values;
  Vector<String> reset;
};

struct Change {
  String path;
  Lines ours, seen;
  Vector<String> keys, reset;
  std::function<void(Lines &lines)> amend = nullptr;
  DISK::Answer answer = DISK::DONE;
  Whole tries = 0;
};

auto known() -> Known &;

auto place() -> String;

auto lay(Change &change) -> Flag;

}  // namespace PIXELS::SESSION::VALUES
