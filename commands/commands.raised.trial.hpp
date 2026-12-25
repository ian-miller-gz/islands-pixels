// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <shell/shell.hpp>

namespace PIXELS::COMMANDS::TRIAL {

constexpr STRING::Hot NAME = "trial";

struct Heard {
  Whole opened = 0;
  Whole applied = 0;
  STRING::Hot left = "none";
  Whole answer = 0, item = 0;
  String path = "none";
  Whole keys = 0;
  Whole layers = 0;
};

auto heard() -> Heard &;

void told(SHELL::Session &session);

}  // namespace PIXELS::COMMANDS::TRIAL
