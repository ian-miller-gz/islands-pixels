// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace MACHINE = PIXELS::PALETTE::MACHINE;

constexpr STRING::Hot USE = "palette machine <name>";
constexpr Whole NAMED = 2;

auto named(const SHELL::Session &session) -> String {
  String name;
  for (Whole at = ::NAMED; at < session.arguments.size(); ++at)
    name += (at == ::NAMED ? "" : " ") + session.arguments[at];
  return name;
}

void machined(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  const String name = ::named(session);
  if (front == 0) return COMMANDS::refused(session, "no picture");
  for (const MACHINE::Machine &one : MACHINE::GET::machines())
    if (one.name == name)
      return static_cast<void>(VIEWS::PALETTE::take(
        front, MACHINE::moved(DOCUMENTS::GET::picture(front).palette, one.id)));
  COMMANDS::refused(session, ::USE);
}

const Flag offered = COMMANDS::offer({"palette", "machine", ::USE, ::machined});

}  // namespace
