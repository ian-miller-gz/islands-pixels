// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../composite.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Cell;
using PICTURE::Size;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "clip";

auto sized(Size size) -> String { return std::format("{}x{}", size.w, size.h); }

auto placed(Size size, STRING::Hot by, Cell at) -> String {
  return std::format("{} {} {},{}", ::sized(size), by, at.x, at.y);
}

auto held() -> String {
  const TOOLS::CLIP::Clip &clip = SESSION::CLIPBOARD::GET::clip();
  return SESSION::CLIPBOARD::GET::held()
           ? ::placed(clip.size, "from", clip.from)
           : "nothing";
}

auto pieced(const PICTURE::Picture &picture) -> String {
  return picture.piece ? ::placed(
                           PICTURE::PIECE::size(*picture.piece), "at",
                           PICTURE::PIECE::corner(*picture.piece))
                       : "none";
}

auto selected(const PICTURE::Picture &picture) -> String {
  if (!picture.selection) return "none";
  const auto [from, to] = PICTURE::box(*picture.selection);
  return std::format("{}x{}", to.x - from.x, to.y - from.y);
}

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const DOCUMENTS::Document &document = DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "clip held {} piece {} selection {} edits {} digest {:08x} shown {:08x} "
      "working {}",
      ::held(), ::pieced(document.picture), ::selected(document.picture),
      document.history.count, PICTURE::digest(document.picture),
      COMPOSITE::digest(SURFACE::GET::shown(front)),
      CLIP::GET::working(front) ? "yes" : "no"));
}

void worked(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  const PIECE::Told &told = PIECE::GET::told();
  session.print(
    std::format(
      "clip work {} held {} piece {} landed frames {} seconds {:.4f}",
      CLIP::GET::working(front) ? "stands" : "rests", ::held(),
      ::pieced(DOCUMENTS::GET::picture(front)), told.frames, told.seconds));
}

template <void (*ACT)(Whole)>
void acted(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  ACT(front);
}

void landed(Whole document) { static_cast<void>(PIECE::land(document)); }

const Flag filed =
  COMMANDS::offer({::NAME, "", "Prints what is held and what lies", ::told}) &&
  COMMANDS::offer({::NAME, "work", "Prints the last landing", ::worked}) &&
  COMMANDS::offer({::NAME, "copy", "Copies", ::acted<CLIP::copy>}) &&
  COMMANDS::offer(
    {::NAME, "visible", "Copies what is shown", ::acted<CLIP::visible>}) &&
  COMMANDS::offer({::NAME, "cut", "Cuts", ::acted<CLIP::cut>}) &&
  COMMANDS::offer({::NAME, "paste", "Pastes", ::acted<CLIP::paste>}) &&
  COMMANDS::offer({::NAME, "delete", "Deletes", ::acted<CLIP::clear>}) &&
  COMMANDS::offer({::NAME, "land", "Lands the piece", ::acted<::landed>});

}  // namespace
