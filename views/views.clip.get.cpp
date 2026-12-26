// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "views.clip.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

auto drawable(const PICTURE::Picture &picture) -> Flag {
  return PICTURE::barred(picture, picture.aimed).layer == NONE;
}

}  // namespace

auto PIXELS::VIEWS::CLIP::GET::copies(Whole document) -> Flag {
  return DOCUMENTS::GET::stands(document) && !working(document);
}

auto PIXELS::VIEWS::CLIP::GET::clears(Whole document) -> Flag {
  if (!copies(document)) return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  return picture.piece || (picture.selection && ::drawable(picture));
}

auto PIXELS::VIEWS::CLIP::GET::pastes(Whole document) -> Flag {
  return copies(document) && SESSION::CLIPBOARD::GET::held() &&
         ::drawable(DOCUMENTS::GET::picture(document));
}
