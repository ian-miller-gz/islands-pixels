// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../../session.hpp"
#include "layers.copies.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace CLIPBOARD = SESSION::CLIPBOARD;
namespace TAKING = TOOLS::CLIP;
namespace STACK = PICTURE::STACK;

constexpr STRING::Hot COPYING = "note.copying", PASTING = "note.pasting";
constexpr STRING::Hot UNDRAWN = "note.undrawn", LIMIT = "note.limit";
constexpr Whole LIVE = 64;

struct Made {
  PICTURE::Picture picture;
  TAKING::Work work;
  PICTURE::Size size;
  Flag drawn = false;
  PICTURE::Edit edit;
};

auto turned(Made &made) -> Flag {
  if (!TAKING::turn(made.work, ::LIVE)) return false;
  const TAKING::Clip clip = TAKING::done(made.work);
  made.drawn = clip.tiles.table != nullptr;
  made.edit =
    STACK::added(made.picture, TAKING::layered(clip, clip.from, made.picture));
  return true;
}

void landed(Whole document, Made &made) {
  if (!made.drawn) return FOOT::note(FOOT::TOLD, ::UNDRAWN);
  const auto answer = DOCUMENTS::apply(document, std::move(made.edit));
  if (answer == DOCUMENTS::LAID && made.size.w > 0)
    LAYERS::pasted(document, made.size);
}

auto large(const Made &made) -> Flag {
  const auto &[tiles, mask, from, size, whole, facts] = made.work.clip;
  if (!mask) return false;
  const PICTURE::Cell to{from.x + Integer(size.w), from.y + Integer(size.h)};
  return (from.x % Integer(PICTURE::SIDE) != 0 ||
          from.y % Integer(PICTURE::SIDE) != 0) &&
         PICTURE::met(made.picture.size, {from, to}).size() > ::LIVE;
}

void begun(
  Whole document, STRING::Hot note, TAKING::Work work,
  PICTURE::Size size = {}) {
  const auto made = std::make_shared<Made>(
    DOCUMENTS::GET::picture(document), std::move(work), size);
  static_cast<void>(MAKING::begin(
    document, {.note = note,
               .large = ::large(*made),
               .turn = [made] { return ::turned(*made); },
               .land = [made, document] { ::landed(document, *made); }}));
}

auto roomy(Whole document) -> Flag {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (picture.layers.size() < STACK::MOST) return true;
  FOOT::note(FOOT::TOLD, ::LIMIT);
  return false;
}

}  // namespace

void PIXELS::VIEWS::LAYERS::duplicate(Whole document) {
  if (!::roomy(document)) return;
  static_cast<void>(act(document, [document] {
    const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
    if (picture.selection)
      return ::begun(document, ::COPYING, TAKING::begin(picture, false));
    static_cast<void>(DOCUMENTS::apply(
      document, STACK::added(picture, STACK::twin(picture, picture.aimed))));
  }));
}

void PIXELS::VIEWS::LAYERS::paste(Whole document) {
  if (!CLIPBOARD::GET::held() || !::roomy(document)) return;
  static_cast<void>(act(document, [document] {
    TAKING::Work work{.clip = CLIPBOARD::GET::clip()};
    work.clip.from = CLIP::GET::seat(document);
    const PICTURE::Size size = work.clip.size;
    ::begun(document, ::PASTING, std::move(work), size);
  }));
}
