// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../composite.hpp"
#include "../../session.hpp"
#include "layers.copies.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace JOINING = COMPOSITE::JOIN;
using Asked = auto (*)(const PICTURE::Picture &) -> JOINING::Answer;

constexpr STRING::Hot HIDDEN = "note.hidden", LOCKED = "note.locked";

auto down(const PICTURE::Picture &picture) -> JOINING::Answer {
  return JOINING::down(picture, picture.aimed);
}

void joined(Whole document, Asked asked) {
  if (!DOCUMENTS::GET::stands(document) || !PIECE::GET::idle(document)) return;
  const auto [refusal, layer, layers] =
    asked(DOCUMENTS::GET::picture(document));
  if (refusal == JOINING::NOTHING) return;
  if (refusal != JOINING::NONE) {
    FOOT::note(FOOT::TOLD, refusal == JOINING::HIDDEN ? ::HIDDEN : ::LOCKED);
    return LAYERS::light(document, layer, refusal == JOINING::LOCKED);
  }
  static_cast<void>(LAYERS::act(document, [document, asked] {
    static_cast<void>(
      JOIN::begin(document, asked(DOCUMENTS::GET::picture(document)).layers));
  }));
}

}  // namespace

void PIXELS::VIEWS::LAYERS::merge(Whole document) {
  ::joined(document, ::down);
}

void PIXELS::VIEWS::LAYERS::flatten(Whole document) {
  ::joined(document, JOINING::flat);
}
