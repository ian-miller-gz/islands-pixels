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

constexpr STRING::Hot NAME = "brush", NOTHING = "none";
constexpr STRING::Hot TOLD = "brush [<tool> <size> round | square]";
constexpr STRING::Hot ROUND = "round", SQUARE = "square";
constexpr Whole TOOL = 1, SIZE = 2, SHAPE = 3, COUNT = 4;

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const STRING::Hot hand = BRUSH::GET::hand();
  const BRUSH::Choice &choice = BRUSH::GET::choice();
  const PICTURE::Tip &tip = choice.tip;
  const auto &[laid, touched, uploads, same] = DRAFT::GET::told();
  const DOCUMENTS::Document &document = DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "brush {} size {} {} corners {} laid {} edits {} digest {:08x} touched "
      "{} uploads {} same {}",
      *hand == '\0' ? ::NOTHING : hand, tip.size,
      tip.round ? ::ROUND : ::SQUARE, choice.corner ? "dropped" : "kept", laid,
      document.history.count, PICTURE::digest(document.picture), touched,
      uploads, same ? "yes" : "no"));
}

void chosen(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == 1) return ::told(session);
  const Flag whole = said.size() == ::COUNT &&
                     (said[::SHAPE] == ::ROUND || said[::SHAPE] == ::SQUARE);
  if (!whole) return COMMANDS::refused(session, ::TOLD);
  ROSTER::take(said[::TOOL].c_str());
  if (said[::TOOL] != BRUSH::GET::hand())
    return COMMANDS::refused(session, ::TOLD);
  BRUSH::Choice choice = BRUSH::GET::choice();
  choice.tip = {STRING::number<Whole>(said[::SIZE]), said[::SHAPE] == ::ROUND};
  BRUSH::choose(said[::TOOL], choice);
}

void outlined(SHELL::Session &session) {
  constexpr STRING::Hot REGIONS[] = {"upper", "lower"};
  Flag any = false;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    const auto &[shown, at, tip, step, dark, light] =
      OUTLINE::TIP::GET::drawn(region);
    if (!shown) continue;
    any = true;
    session.print(
      std::format(
        "outline {} at {},{} size {} {} pieces {} {} ink {}", REGIONS[region],
        at.x, at.y, tip.size, tip.round ? ::ROUND : ::SQUARE, dark, light,
        tip.inked ? "yes" : "no"));
  }
  if (!any) session.print("outline none");
}

const Flag filed =
  COMMANDS::offer({::NAME, "", ::TOLD, ::chosen}) &&
  COMMANDS::offer(
    {::NAME, "outline", "Prints the outline under the pointer", ::outlined});

}  // namespace
