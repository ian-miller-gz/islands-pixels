// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>
#include <utility>

#include "../session.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "layer", TOLD = "layer <lock | show> <on | off>";
constexpr STRING::Hot AIMED = "layer aim <row>";
constexpr STRING::Hot STATES[] = {"off", "on"};
constexpr Whole STATE = 2;

void turned(SHELL::Session &session, Flag Facts::*fact) {
  const Vector<String> &said = session.arguments;
  const Whole front = DOCUMENTS::GET::front();
  for (Whole state = 0; state < std::size(::STATES); ++state) {
    if (said.size() <= ::STATE || said[::STATE] != ::STATES[state]) continue;
    if (front == 0) return COMMANDS::refused(session, "no picture");
    if (!DOCUMENTS::ready(front))
      return COMMANDS::refused(session, "a piece is landing");
    const Picture &before = DOCUMENTS::GET::picture(front);
    Picture after = before;
    after.layers[place(before, before.aimed)].facts.*fact = state != 0;
    static_cast<void>(
      DOCUMENTS::apply(front, edit(STACKED, before, std::move(after))));
    return;
  }
  COMMANDS::refused(session, ::TOLD);
}

void aimed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const Picture &picture = DOCUMENTS::GET::picture(front);
  const Whole rows = picture.layers.size();
  const Whole row =
    said.size() > ::STATE ? STRING::number<Whole>(said[::STATE], rows) : rows;
  if (row >= rows) return COMMANDS::refused(session, ::AIMED);
  if (!DOCUMENTS::ready(front))
    return COMMANDS::refused(session, "a piece is landing");
  DOCUMENTS::aim(front, STACK::layer(picture, row));
}

const Flag offered =
  COMMANDS::offer({::NAME, "aim", ::AIMED, ::aimed}) &&
  COMMANDS::offer(
    {::NAME, "lock", ::TOLD,
     [](SHELL::Session &session) { ::turned(session, &Facts::locked); }}) &&
  COMMANDS::offer({::NAME, "show", ::TOLD, [](SHELL::Session &session) {
                     ::turned(session, &Facts::shown);
                   }});

}  // namespace
