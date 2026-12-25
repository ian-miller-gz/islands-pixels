// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>

#include "../disk.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;

constexpr STRING::Hot KINDS[] = {"none", "write", "sync", "full"};
constexpr DISK::Failure FAILURES[] = {
  DISK::NOTHING, DISK::WRITE, DISK::SYNC, DISK::ROOM};
constexpr STRING::Hot TOLD = "disk fail <none | write | sync | full>";
constexpr Whole KIND = 2;

void failed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  for (Whole row = 0; row < std::size(::KINDS); ++row)
    if (said.size() > ::KIND && said[::KIND] == ::KINDS[row])
      return DISK::fail(::FAILURES[row]);
  COMMANDS::refused(session, ::TOLD);
}

const Flag filed = COMMANDS::offer({"disk", "fail", ::TOLD, ::failed});

}  // namespace
