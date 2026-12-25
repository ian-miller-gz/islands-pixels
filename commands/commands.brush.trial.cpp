// SPDX-License-Identifier: AGPL-3.0-or-later
#include <generated/profile.hpp>
#include <generated/values.hpp>

#if SR_PROFILE == SR_DEBUG
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "brush", OWNER = "brush.held";
constexpr STRING::Hot SHARE = "brush share <tiles>";
constexpr STRING::Hot HELD = "brush held <on | off>", STATES[] = {"off", "on"};
constexpr Whole SAID = 2;

auto said(const SHELL::Session &session) -> String {
  const Vector<String> &said = session.arguments;
  return said.size() == ::SAID + 1 ? said[::SAID] : "";
}

void shared(SHELL::Session &session) {
  const Whole tiles = STRING::number<Whole>(::said(session));
  if (tiles == 0) return COMMANDS::refused(session, ::SHARE);
  VIEWS::BRUSH::share(tiles);
}

void held(SHELL::Session &session) {
  const String state = ::said(session);
  const Whole front = DOCUMENTS::GET::front();
  if (state == ::STATES[0]) return VIEWS::SURFACE::back(front, ::OWNER);
  const Flag taken =
    state == ::STATES[1] &&
    VIEWS::SURFACE::show(front, ::OWNER, DOCUMENTS::GET::picture(front));
  if (!taken) COMMANDS::refused(session, ::HELD);
}

const Flag filed = COMMANDS::offer({::NAME, "share", ::SHARE, ::shared}) &&
                   COMMANDS::offer({::NAME, "held", ::HELD, ::held});

}  // namespace
#endif
