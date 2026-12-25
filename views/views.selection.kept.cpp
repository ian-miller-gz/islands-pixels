// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>

#include "../session.hpp"
#include "views.selection.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Mask;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace SELECT = TOOLS::SELECT;

struct Kept {
  PICTURE::Selection whole;
  PICTURE::Cell at;
  PICTURE::Selection cut;
};
Map<Whole, Kept> kept;

void told(const DOCUMENTS::Told &told) {
  const auto &[kind, before, after, corner] = told.edit;
  const auto found = ::kept.find(told.document);
  if (kind != PICTURE::FRAMED || found == ::kept.end()) return;
  const Flag back = told.way == DOCUMENTS::UNDONE;
  const Integer sign = back ? 1 : -1;
  auto &[whole, at, cut] = found->second;
  at = {at.x + sign * corner.x, at.y + sign * corner.y};
  Mask moved =
    PICTURE::shifted(*whole, at.x, at.y, back ? before.size : after.size);
  cut = moved.tiles.empty() ? nullptr
                            : std::make_shared<const Mask>(std::move(moved));
}

const Flag filed = DOCUMENTS::offer(
  {.name = "selection", .told = ::told, .closed = [](Whole document) {
     ::kept.erase(document);
   }});

}  // namespace

void PIXELS::VIEWS::SELECTION::all(Whole document) {
  if (vacant(document))
    take(
      document, SELECT::rest({}, DOCUMENTS::GET::picture(document).size),
      SELECT::NEW);
}

void PIXELS::VIEWS::SELECTION::none(Whole document) {
  if (!vacant(document)) return;
  const PICTURE::Selection before = DOCUMENTS::GET::picture(document).selection;
  if (before && take(document, {before->size, {}}, SELECT::NEW))
    ::kept.insert_or_assign(document, Kept{before, {}, before});
}

void PIXELS::VIEWS::SELECTION::rest(Whole document) {
  if (!vacant(document)) return;
  const Picture &picture = DOCUMENTS::GET::picture(document);
  const Mask standing = picture.selection ? *picture.selection : Mask{};
  take(document, SELECT::rest(standing, picture.size), SELECT::NEW);
}

void PIXELS::VIEWS::SELECTION::last(Whole document) {
  const PICTURE::Selection before = GET::last(document);
  if (before && vacant(document)) take(document, *before, SELECT::NEW);
}

auto PIXELS::VIEWS::SELECTION::GET::last(Whole document) -> PICTURE::Selection {
  const auto found = ::kept.find(document);
  return found == ::kept.end() ? nullptr : found->second.cut;
}
