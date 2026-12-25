// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../disk.hpp"
#include "../session.hpp"
#include "views.frame.hpp"
#include "views.piece.hpp"
#include "views.roster.hpp"
#include "views.texture.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "piece";
constexpr Whole LANDS = 120;

Vector<Whole> asked;
PIECE::Told last;
Float since = 0.0f;
Whole from = 0;

void landing(Whole document) {
  if (
    PIECE::GET::standing(document) && !std::ranges::contains(::asked, document))
    ::asked.push_back(document);
}

void turned() {
  for (const Whole document : std::exchange(::asked, {}))
    if (!PIECE::GET::idle(document))
      ::landing(document);
    else
      static_cast<void>(DOCUMENTS::ready(document));
}

void told(const DOCUMENTS::Told &told) {
  const auto &[kind, before, after, corner] = told.edit;
  if (kind != PICTURE::PIECED || told.way != DOCUMENTS::DONE) return;
  if (!before.piece || after.piece) return;
  ::last = {TEXTURE::GET::frame() - ::from, DISK::GET::clock() - ::since};
}

void handed(STRING::Hot, STRING::Hot) {
  if (ROSTER::GET::hand().picks) ::landing(DOCUMENTS::GET::front());
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::LANDS, .turn = ::turned}) &&
  ROSTER::offer(ROSTER::Hearer{.name = ::NAME, .turned = ::handed}) &&
  DOCUMENTS::offer(
    {.name = ::NAME,
     .told = ::told,
     .aimed = ::landing,
     .closed = [](Whole document) { std::erase(::asked, document); }});

}  // namespace

auto PIXELS::VIEWS::PIECE::land(Whole document) -> Flag {
  if (!GET::standing(document)) return false;
  ::landing(document);
  ::since = DISK::GET::clock();
  ::from = TEXTURE::GET::frame();
  return true;
}

auto PIXELS::VIEWS::PIECE::GET::told() -> const Told & { return ::last; }
