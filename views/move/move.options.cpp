// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "move.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Piece;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot PAGE = "tools", OPTIONS = "move.options";
constexpr STRING::Hot OUTLINE = "move.outline", COVER = "move.cover";
constexpr Float DEEP = 56.0f;
constexpr Whole ASKED = 10;

void covered(GUI::Handle page, const Piece *piece) {
  Flag &cover = MOVE::choice().cover;
  const Flag stood = piece == nullptr ? cover : piece->cover;
  const Flag now = CELLS::ticked(page, ::COVER, stood);
  CELLS::tick(page, ::COVER, now);
  if (now == stood) return;
  cover = now;
  if (piece == nullptr || STEPS::GET::standing()) return;
  LIFT::act(DOCUMENTS::GET::front(), {}, [now](Piece one) {
    one.cover = now;
    return one;
  });
}

void turned() {
  if (!MOVE::handed()) return;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  const auto piece = DOCUMENTS::GET::picture(DOCUMENTS::GET::front()).piece;
  Flag &outline = MOVE::choice().outline;
  if (!piece) outline = CELLS::ticked(page, ::OUTLINE, outline);
  CELLS::tick(page, ::OUTLINE, outline);
  CELLS::dim(page, ::OUTLINE, piece != nullptr);
  ::covered(page, piece.get());
  SELECTION::hang(page, {::OPTIONS, ::DEEP});
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::OPTIONS, .stage = TURN, .rank = ::ASKED, .turn = ::turned});

}  // namespace
