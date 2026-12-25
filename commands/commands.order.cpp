// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace STACK = PICTURE::STACK;
namespace CARRY = VIEWS::CARRY::GET;

constexpr STRING::Hot MOVED = "layer move <row>", RESTS = "carry none";
constexpr Whole COUNT = 3, ROW = 2;

auto carried(const PICTURE::Picture &picture) -> String {
  const Whole layer = VIEWS::LAYERS::GET::told().carried;
  if (layer == 0 || !CARRY::carrying()) return ::RESTS;
  return std::format(
    "carry {} gap {}", PICTURE::layer(picture, layer).facts.name, CARRY::gap());
}

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const auto &[id, origin, picture, history] = DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "{} line {} first {} edits {}", ::carried(picture),
      CARRY::lined() ? "shown" : "hidden", VIEWS::LAYERS::GET::told().first,
      history.count));
}

void moved(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const Whole rows = DOCUMENTS::GET::picture(front).layers.size();
  const Whole row =
    said.size() == ::COUNT ? STRING::number<Whole>(said[::ROW], rows) : rows;
  if (row >= rows) return COMMANDS::refused(session, ::MOVED);
  if (!VIEWS::PIECE::GET::idle(front) || !DOCUMENTS::ready(front))
    return COMMANDS::refused(session, "the picture is not free");
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  static_cast<void>(
    DOCUMENTS::apply(front, STACK::moved(picture, picture.aimed, row)));
}

const Flag offered =
  COMMANDS::offer({"carry", "", "Prints the layer in the hand", ::told}) &&
  COMMANDS::offer({"layer", "move", ::MOVED, ::moved});

}  // namespace
