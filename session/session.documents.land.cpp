// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>

#include "../cartridge.hpp"
#include "../work.hpp"
#include "session.documents.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::DOCUMENTS;
namespace PIECE = PICTURE::PIECE;

constexpr STRING::Hot NOTE = "note.pasting";

auto asked(Whole document, PIECE::Work begun) -> Flag {
  const auto work = std::make_shared<PIECE::Work>(std::move(begun));
  return WORK::ACTS::ask(
    {document,
     ::NOTE,
     {.turn = [work] { return PIECE::turn(*work, PIECE::LIVE); },
      .land =
        [work, document] {
          static_cast<void>(apply(document, PIECE::done(*work)));
        },
      .drop = nullptr}});
}

}  // namespace

auto PIXELS::SESSION::DOCUMENTS::ready(Whole document) -> Flag {
  const PICTURE::Picture &picture = GET::picture(document);
  if (!picture.piece) return true;
  if (WORK::ACTS::GET::busy(document)) return false;
  PIECE::Work work = PIECE::begin(picture);
  if (work.reached.size() > PIECE::LIVE) {
    static_cast<void>(::asked(document, std::move(work)));
    return false;
  }
  static_cast<void>(PIECE::turn(work, PIECE::LIVE));
  return apply(document, PIECE::done(work)) == LAID;
}

void PIXELS::SESSION::DOCUMENTS::aim(Whole document, Whole layer) {
  Document *aimed = held(document);
  if (aimed == nullptr || aimed->picture.aimed == layer) return;
  if (PICTURE::place(aimed->picture, layer) == NONE) return;
  aimed->picture.aimed = layer;
  tell(hearers(), &Hearer::aimed, document);
}

auto PIXELS::SESSION::DOCUMENTS::free(Whole document) -> Flag {
  if (!GET::stands(document)) return false;
  const PICTURE::Picture &picture = GET::picture(document);
  const PICTURE::Bar bar = PICTURE::barred(picture, picture.aimed);
  if (bar.layer == NONE) return true;
  tell(hearers(), &Hearer::refused, document, bar);
  return false;
}
