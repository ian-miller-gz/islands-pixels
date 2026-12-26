// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace KEPT = SESSION::FILING;

constexpr STRING::Hot NONE = "none";
constexpr STRING::Hot WORKING[] = {"opening", "saving", "exporting"};

auto told(const String &text) -> String { return text.empty() ? NONE : text; }

auto working() -> String {
  for (Whole kind = KEPT::OPENED; kind <= KEPT::EXPORTED; ++kind)
    if (KEPT::GET::working(KEPT::Kind(kind)) > 0) return ::WORKING[kind];
  return NONE;
}

auto exported(Whole front) -> String {
  const auto [path, scale] = SESSION::EXPORT::GET::last(front);
  const PICTURE::Size size = DOCUMENTS::GET::picture(front).size;
  if (path.empty()) return ::NONE;
  return std::format(
    "{} {} {}x{}", path, scale, size.w * scale, size.h * scale);
}

void stated(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  const auto &[document, origin, picture, history] =
    DOCUMENTS::GET::document(front);
  const String mark = KEPT::GET::unsaved(front) ? "• " : "";
  session.print(
    std::format(
      "file open {} front {} path {} edits {} digest {:08x} working {} "
      "question {} note {} export {}",
      DOCUMENTS::GET::all().size(), ::told(mark + KEPT::GET::name(front)),
      ::told(origin.path), history.count,
      front == 0 ? 0 : PICTURE::digest(picture), ::working(),
      ::told(QUESTION::GET::standing()), ::told(FOOT::GET::note()),
      ::exported(front)));
}

void worked(SHELL::Session &session) {
  const String kind = ::working();
  session.print("file " + (kind == ::NONE ? "rests" : "at " + kind));
}

const Flag offered =
  COMMANDS::offer({"file", "", "Prints the front picture's file", ::stated}) &&
  COMMANDS::offer({"file", "work", "Prints which file is in hand", ::worked});

}  // namespace
