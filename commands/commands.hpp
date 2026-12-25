// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <shell/shell.hpp>

namespace PIXELS::COMMANDS {

struct Row {
  STRING::Hot name = "", term = "", told = "";
  void (*act)(SHELL::Session &session) = nullptr;
};

auto offer(const Row &row) -> Flag;

void refused(SHELL::Session &session, const String &why);

auto refusal(Whole document) -> String;

auto table() -> const Vector<SHELL::Command> &;

}  // namespace PIXELS::COMMANDS
