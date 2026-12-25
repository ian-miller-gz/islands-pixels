// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace KEPT = SESSION::SHELF;

constexpr STRING::Hot IMPORT = "shelf import <path>";
constexpr STRING::Hot EXPORT = "shelf export <path>";
constexpr Whole BEHIND = 2;

auto named(const String &name) -> String {
  return name.empty() ? "none" : name;
}

void told(SHELL::Session &session) {
  const Vector<KEPT::Entry> &entries = KEPT::GET::entries();
  const auto &offers = SESSION::LIBRARY::GET::offers();
  const Whole marked = SHELF::GET::marked();
  session.print(
    std::format(
      "shelf {} of {} window {} marked {} question {} note {}", entries.size(),
      offers.size(), ::named(RAISED::GET::standing()),
      marked == NONE ? "none" : offers[marked].palette.name,
      ::named(QUESTION::GET::standing()), ::named(FOOT::GET::note())));
  for (Whole at = 0; at < entries.size(); ++at) {
    const auto &[file, palette] = entries[at];
    session.print(
      std::format(
        "kept {} {} {} {}", at, palette.name, palette.swatches.size(),
        ::named(file)));
  }
}

void worked(SHELL::Session &session) {
  session.print(
    std::format(
      "shelf work {} seconds {:.4f}",
      KEPT::GET::waiting() > 0 ? "stands" : "rests", KEPT::GET::seconds()));
}

auto path(const SHELL::Session &session) -> String {
  String path;
  for (Whole at = ::BEHIND; at < session.arguments.size(); ++at)
    path += (at == ::BEHIND ? "" : " ") + session.arguments[at];
  return path;
}

template <void (*ACT)(const String &), const STRING::Hot &USE>
void filed(SHELL::Session &session) {
  const String path = ::path(session);
  if (path.empty()) return COMMANDS::refused(session, USE);
  ACT(path);
}

const Flag offered =
  COMMANDS::offer({SHELF::NAME, "", "Prints the kept palettes", ::told}) &&
  COMMANDS::offer(
    {SHELF::NAME, "work", "Prints how long an act took", ::worked}) &&
  COMMANDS::offer(
    {SHELF::NAME, "import", ::IMPORT, ::filed<SHELF::fetch, ::IMPORT>}) &&
  COMMANDS::offer(
    {SHELF::NAME, "export", ::EXPORT, ::filed<SHELF::write, ::EXPORT>});

}  // namespace
