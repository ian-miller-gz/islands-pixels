// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "../../work.hpp"
#include "gradient.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using GRADIENT::Act;
using GRADIENT::act;
using Search = std::shared_ptr<PICTURE::SEARCH::Work>;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot DRAWING = "note.drawing", OUTSIDE = "note.outside";
constexpr Whole SHARE = 64;

void known(PICTURE::Mask mask) {
  Act &now = act();
  now.search = nullptr;
  now.mask = std::move(mask);
  for (const auto &[tile, rows] : now.mask.tiles) now.tiles.push_back(tile);
  now.known = true;
}

auto job(const Search &search) -> WORK::Job {
  return {
    .turn = [search] { return PICTURE::SEARCH::turn(*search, ::SHARE); },
    .land =
      [search] {
        if (act().search == search) ::known(PICTURE::SEARCH::done(*search));
      },
    .drop =
      [search] {
        if (act().search != search) return;
        act().search = nullptr;
        static_cast<void>(GRADIENT::drop());
      }};
}

auto allowed(const PICTURE::Picture &picture, PICTURE::Cell at) -> Flag {
  if (PICTURE::seat(picture.size, at) == NONE) return false;
  if (!picture.selection || PICTURE::chosen(*picture.selection, at))
    return true;
  FOOT::note(FOOT::TOLD, ::OUTSIDE);
  return false;
}

void begun(const PICTURE::Picture &picture) {
  Act &now = act();
  if (!::allowed(picture, now.ends.from))
    return static_cast<void>(GRADIENT::drop());
  now.search = std::make_shared<PICTURE::SEARCH::Work>(PICTURE::SEARCH::begin(
    picture.size, COMPOSITE::reader(picture, false), now.ends.from, {},
    picture.selection));
  if (PICTURE::SEARCH::turn(*now.search, ::SHARE))
    return ::known(PICTURE::SEARCH::done(*now.search));
  if (!WORK::ACTS::ask({now.document, ::DRAWING, ::job(now.search)}))
    now.search = nullptr;
}

}  // namespace

auto PIXELS::VIEWS::GRADIENT::sought() -> Flag {
  const Act &now = act();
  if (now.known || now.search) return now.known;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(now.document);
  if (now.choice.region)
    ::begun(picture);
  else
    ::known(PICTURE::rest({.size = picture.size}));
  return act().known;
}
