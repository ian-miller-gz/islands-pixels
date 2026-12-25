// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../../session.hpp"
#include "move.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Piece;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace MOVING = TOOLS::MOVE;

constexpr STRING::Hot PAGE = "tools", SCALE = "turn.scale";
constexpr Whole ASKED = 9;

auto standing(Whole document) -> std::pair<Whole, Whole> {
  if (!MOVE::able(document)) return {1, 1};
  const Piece piece = MOVING::first(DOCUMENTS::GET::picture(document));
  return {piece.scale, MOVING::largest(piece)};
}

void typed(Whole document, Whole times) {
  if (STEPS::GET::standing()) return;
  LIFT::act(document, MOVE::lift(false), [times](Piece one) {
    return MOVING::scaled(one, times);
  });
}

void turned() {
  if (!SELECTION::GET::picks() && !MOVE::handed()) return;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  const Whole front = DOCUMENTS::GET::front();
  const Flag able = MOVE::able(front);
  const auto [now, most] = ::standing(front);
  const Whole given = Whole(
    std::clamp(
      NUMBER::given(page, ::SCALE, Integer(now)), Integer{1}, Integer(most)));
  if (given != now) ::typed(front, given);
  NUMBER::write(
    page, {::SCALE, Integer(::standing(front).first), 1, Integer(most)});
  CELLS::dim(page, ::SCALE, !able);
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::SCALE, .stage = TURN, .rank = ::ASKED, .turn = ::turned});

}  // namespace
