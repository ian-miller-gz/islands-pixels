// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../text.hpp"
#include "split/split.hpp"
#include "views.ants.hpp"
#include "views.foot.hpp"
#include "views.frame.hpp"
#include "views.piece.hpp"
#include "views.regions.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "piece.shown", SIZE = "canvas.size";
constexpr Whole SAID = 950;
constexpr Whole SHOWN = 960;

struct Kept {
  PICTURE::Piece piece;
  PICTURE::Selection shape;
};
Map<Whole, Kept> kept;
Map<Whole, PICTURE::Piece> hands;

auto standing(Whole document) -> const PICTURE::Piece * {
  const auto held = ::hands.find(document);
  return held == ::hands.end() ? DOCUMENTS::GET::picture(document).piece.get()
                               : &held->second;
}

auto alike(const PICTURE::Piece &one, const PICTURE::Piece &other) -> Flag {
  return one.mask == other.mask && one.flipped == other.flipped &&
         one.quarters == other.quarters && one.scale == other.scale;
}

void outlined(Whole document) {
  const PICTURE::Piece *piece = ::standing(document);
  if (piece == nullptr) {
    ::kept.erase(document);
    return ANTS::hide(document, ANTS::LOOSE);
  }
  Kept &last = ::kept[document];
  if (!last.shape || !::alike(last.piece, *piece))
    last = {*piece, PICTURE::PIECE::shape(*piece)};
  ANTS::show(document, ANTS::LOOSE, last.shape);
  ANTS::shift(document, ANTS::LOOSE, PICTURE::PIECE::corner(*piece));
}

void shown() {
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    if (const Whole document = REGIONS::GET::document(region); document != 0)
      ::outlined(document);
  ::hands.clear();
}

void said() {
  const PICTURE::Piece *piece = ::standing(DOCUMENTS::GET::front());
  if (piece == nullptr) return;
  const auto [w, h] = PICTURE::PIECE::size(*piece);
  FOOT::say(
    FOOT::SIZE,
    PIXELS::TEXT::fill(::SIZE, {std::to_string(w), std::to_string(h)}));
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = "piece.said", .stage = TURN, .rank = ::SAID, .turn = ::said}) &&
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::shown}) &&
  DOCUMENTS::offer(
    {.name = ::NAME, .closed = [](Whole document) { ::kept.erase(document); }});

}  // namespace

void PIXELS::VIEWS::PIECE::hold(Whole document, const PICTURE::Piece &piece) {
  ::hands.insert_or_assign(document, piece);
}
