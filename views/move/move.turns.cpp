// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "move.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace MOVING = TOOLS::MOVE;

constexpr STRING::Hot PAGE = "tools", REST = "place", IDLE = "idle";
constexpr Whole ASKED = 9;

struct Button {
  STRING::Hot id = "";
  MOVING::Turn turn = MOVING::LEFT;
};
constexpr Button BUTTONS[] = {
  {"turn.left", MOVING::LEFT},
  {"turn.right", MOVING::RIGHT},
  {"turn.across", MOVING::ACROSS},
  {"turn.down", MOVING::DOWN}};

void turned() {
  const GUI::Handle page = FACE::GET::page(::PAGE);
  const Flag shown = SELECTION::GET::picks() || MOVE::handed();
  GUI::set(page, SELECTION::TURNS, GUI::Visibility{shown});
  if (!shown) return;
  const Flag able = MOVE::able(DOCUMENTS::GET::front());
  const Flag ours = FACE::GET::over() == page && !STEPS::GET::standing();
  for (const auto &[id, turn] : ::BUTTONS) {
    if (GUI::GET::clicked(page, id) && ours) MOVE::turn(turn);
    GUI::set(page, id, GUI::Style{able ? ::REST : ::IDLE});
  }
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = SELECTION::TURNS,
    .stage = TURN,
    .rank = ::ASKED,
    .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::MOVE::turn(MOVING::Turn turn) {
  const Whole front = DOCUMENTS::GET::front();
  if (able(front))
    LIFT::act(front, lift(false), [turn](Piece one) {
      return MOVING::turned(one, turn);
    });
}
