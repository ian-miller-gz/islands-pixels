// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <string_view>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot WINDOWS[] = {"new", "sized"}, NOTHING = "none";

auto stands() -> STRING::Hot {
  const std::string_view name = RAISED::GET::standing();
  for (const STRING::Hot one : ::WINDOWS)
    if (name == one) return one;
  return ::NOTHING;
}

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const auto &[document, origin, picture, history] =
    DOCUMENTS::GET::document(front);
  const auto &[x, y, w, h] =
    SIZED::GET::stands(front) ? SIZED::GET::frame() : SIZED::GET::whole(front);
  session.print(
    std::format(
      "sized {} document {} picture {}x{} frame {},{} {}x{} edits {} digest "
      "{:08x}",
      ::stands(), document, picture.size.w, picture.size.h, x, y, w, h,
      history.count, PICTURE::digest(picture)));
}

void worked(SHELL::Session &session) {
  session.print(
    std::format(
      "sized work {} frames {}", SIZED::GET::working() ? "stands" : "rests",
      SIZED::GET::waited()));
}

const Flag filed =
  COMMANDS::offer(
    {"sized", "", "Prints the frame round the picture", ::told}) &&
  COMMANDS::offer({"sized", "work", "Prints how long an apply took", ::worked});

}  // namespace
