// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace KEPT = SESSION::RECOVER;

constexpr STRING::Hot NONE = "none";
constexpr STRING::Hot WINDOWS[] = {"none", "offer", "list"};
constexpr STRING::Hot CAUSES[] = {"open", "saved", "closed", "discarded"};

auto told(const String &text) -> String { return text.empty() ? NONE : text; }

auto small(const KEPT::Entry &one) -> STRING::Hot {
  if (!one.drawn) return "waits";
  return one.small.empty() ? "none" : "yes";
}

void row(SHELL::Session &session, Whole at, const KEPT::Entry &one) {
  const Flag newer = one.health == JOURNAL::NEWER;
  session.print(
    std::format(
      "row {} {} {}x{} edits {} cause {} small {}", at,
      newer ? "newer" : ::told(one.name), one.size.w, one.size.h, one.edits,
      ::CAUSES[one.cause], ::small(one)));
}

void stated(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  const auto &[document, origin, picture, history] =
    DOCUMENTS::GET::document(front);
  const Vector<KEPT::Entry> &entries = KEPT::GET::entries();
  const String mark = SESSION::FILING::GET::unsaved(front) ? "• " : "";
  session.print(
    std::format(
      "recover window {} rows {} open {} front {} stands {} digest {:08x} "
      "note {}",
      ::WINDOWS[RECOVER::GET::mode()],
      KEPT::GET::ready() ? std::to_string(entries.size()) : "unread",
      DOCUMENTS::GET::all().size(),
      ::told(mark + SESSION::FILING::GET::name(front)),
      HISTORY::standing(history), front == 0 ? 0 : PICTURE::digest(picture),
      ::told(FOOT::GET::note())));
  for (Whole at = 0; at < entries.size(); ++at) ::row(session, at, entries[at]);
}

void worked(SHELL::Session &session) {
  session.print(
    std::format(
      "recover work {} window {}", KEPT::GET::ready() ? "rests" : "reads",
      ::WINDOWS[RECOVER::GET::mode()]));
}

const Flag offered =
  COMMANDS::offer(
    {"recover", "", "Prints the pictures that can be recovered", ::stated}) &&
  COMMANDS::offer(
    {"recover", "work", "Prints whether the folder was read", ::worked});

}  // namespace
