// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "../disk.hpp"
#include "../session.hpp"
#include "views.piece.hpp"
#include "views.wand.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

WAND::Choice chosen;
WAND::Told last;

}  // namespace

auto PIXELS::VIEWS::WAND::asked() -> Map<Whole, Asked> & {
  static Map<Whole, Asked> rows;
  return rows;
}

void PIXELS::VIEWS::WAND::choose(const Choice &choice) {
  ::chosen = choice;
  ::chosen.tolerance = std::min(choice.tolerance, TOOLS::FILL::MOST);
}

void PIXELS::VIEWS::WAND::press(
  Whole document, PICTURE::Cell at, SELECTION::Join join) {
  if (GET::working(document)) return;
  tell({});
  if (PIECE::land(document)) return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const Flag grey = PICTURE::seat(picture.size, at) == NONE;
  if (grey && join != TOOLS::SELECT::NEW) return;
  asked().emplace(
    document, Asked{
                .at = at,
                .grey = grey,
                .layer = picture.aimed,
                .choice = ::chosen,
                .join = join,
                .since = DISK::GET::clock()});
}

void PIXELS::VIEWS::WAND::tell(const Told &told) { ::last = told; }

auto PIXELS::VIEWS::WAND::GET::choice() -> const Choice & { return ::chosen; }

auto PIXELS::VIEWS::WAND::GET::working(Whole document) -> Flag {
  return asked().contains(document);
}

auto PIXELS::VIEWS::WAND::GET::told() -> const Told & { return ::last; }
