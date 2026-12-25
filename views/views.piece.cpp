// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.piece.hpp"

#include "../session.hpp"
#include "../work.hpp"
#include "views.steps.hpp"
#include "views.surface.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

template <auto (*ACT)(Whole)->Flag>
auto fronted() -> Flag {
  return ACT(DOCUMENTS::GET::front());
}

const Flag filed = STEPS::offer(
  STEPS::Step{
    .name = "piece",
    .rank = STEPS::PIECE,
    .escape = ::fronted<PIECE::back>,
    .enter = ::fronted<PIECE::land>});

}  // namespace

auto PIXELS::VIEWS::PIECE::lay(Whole document, const PICTURE::Piece &piece)
  -> Answer {
  if (!DOCUMENTS::GET::stands(document)) return REFUSED;
  if (!GET::idle(document)) return WAIT;
  if (GET::moved(document) && !DOCUMENTS::ready(document)) return WAIT;
  if (!DOCUMENTS::free(document)) return REFUSED;
  static_cast<void>(DOCUMENTS::apply(
    document,
    PICTURE::PIECE::pasted(DOCUMENTS::GET::picture(document), piece)));
  return LAID;
}

auto PIXELS::VIEWS::PIECE::back(Whole document) -> Flag {
  if (!GET::standing(document) || !GET::idle(document)) return false;
  return DOCUMENTS::apply(
           document, PICTURE::PIECE::back(DOCUMENTS::GET::picture(document))) ==
         DOCUMENTS::LAID;
}

auto PIXELS::VIEWS::PIECE::GET::standing(Whole document) -> Flag {
  return DOCUMENTS::GET::picture(document).piece != nullptr;
}

auto PIXELS::VIEWS::PIECE::GET::moved(Whole document) -> Flag {
  return standing(document) && DOCUMENTS::GET::picture(document).piece->moved;
}

auto PIXELS::VIEWS::PIECE::GET::idle(Whole document) -> Flag {
  return *SURFACE::GET::trial(document) == '\0' &&
         !WORK::ACTS::GET::busy(document);
}
