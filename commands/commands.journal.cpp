// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <utility>

#include "../session.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using GUARD::Found;

constexpr STRING::Hot NOTHING = "none";
constexpr Whole RECORDS = 64;

void stated(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const GUARD::State state = GUARD::GET::state(front);
  session.print(
    std::format(
      "journal edits {} written {} synced {} longest {:.2f} s failed {} file "
      "{} guarded {}",
      state.edits, state.written, state.synced, state.longest, state.failed,
      state.bytes, state.guarded ? "yes" : "no"));
}

auto loaded(const String &file) -> JOURNAL::Read {
  Vector<Byte> bytes;
  static_cast<void>(
    DISK::read(GUARD::GET::folder() + "/" + file, bytes, JOURNAL::LARGEST));
  JOURNAL::Reading reading = JOURNAL::open(std::move(bytes));
  while (!JOURNAL::turn(reading, ::RECORDS)) continue;
  return JOURNAL::done(reading);
}

auto opened(const Found &found) -> Whole {
  JOURNAL::Read read = ::loaded(found.file);
  const DOCUMENTS::Origin origin{
    read.head.name, read.head.path, read.head.number, true};
  return GUARD::take(found.file, std::move(read), origin);
}

void taken(SHELL::Session &session) {
  Vector<Found> all = GUARD::list();
  std::erase_if(
    all, [](const Found &one) { return one.cause != JOURNAL::OPEN; });
  std::ranges::sort(all, std::ranges::greater(), &Found::began);
  for (const Found &one : all)
    if (::opened(one) != 0) return ::stated(session);
  session.print(::NOTHING);
}

const Flag offered =
  COMMANDS::offer(
    {"journal", "", "Prints how the picture is protected", ::stated}) &&
  COMMANDS::offer(
    {"journal", "take", "Opens the newest unanswered journal", ::taken});

}  // namespace
