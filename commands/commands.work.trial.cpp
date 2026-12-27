// SPDX-License-Identifier: AGPL-3.0-or-later
#include <generated/profile.hpp>
#include <generated/values.hpp>

#if SR_PROFILE == SR_DEBUG
#include "../work.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;

constexpr STRING::Hot HELD = "work held <on | off>", STATES[] = {"off", "on"};
constexpr Whole SAID = 2;

void held(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const String state = said.size() == ::SAID + 1 ? said[::SAID] : "";
  if (state != ::STATES[0] && state != ::STATES[1])
    return COMMANDS::refused(session, ::HELD);
  WORK::hold(state == ::STATES[1]);
}

const Flag filed = COMMANDS::offer({"work", "held", ::HELD, ::held});

}  // namespace
#endif
