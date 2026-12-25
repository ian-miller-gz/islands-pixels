// SPDX-License-Identifier: AGPL-3.0-or-later
#include <generated/profile.hpp>
#include <generated/values.hpp>

#if SR_PROFILE == SR_DEBUG
#include <atomic>
#include <chrono>
#include <thread>

#include "../cartridge.hpp"
#include "../work.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;

constexpr STRING::Hot NAME = "clip", HELD = "clip queue <on | off>";
constexpr STRING::Hot STATES[] = {"off", "on"};
constexpr Whole SAID = 2, COUNT = 3;
constexpr std::chrono::milliseconds REST{1};

std::atomic<Flag> holds{false};

auto freed() -> Flag {
  std::this_thread::sleep_for(::REST);
  return !::holds;
}

void queued(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const String state = said.size() == ::COUNT ? said[::SAID] : "";
  if (state != ::STATES[0] && state != ::STATES[1])
    return COMMANDS::refused(session, ::HELD);
  ::holds = state == ::STATES[1];
  if (::holds)
    static_cast<void>(
      WORK::ACTS::ask({.document = NONE, .job = {.turn = ::freed}}));
}

const Flag filed = COMMANDS::offer({::NAME, "queue", ::HELD, ::queued});

}  // namespace
#endif
