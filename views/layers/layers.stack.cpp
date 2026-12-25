// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace STACK = PICTURE::STACK;

constexpr STRING::Hot LIMIT = "note.limit", LOCKED = "note.locked";

}  // namespace

void PIXELS::VIEWS::LAYERS::add(Whole document) {
  if (DOCUMENTS::GET::picture(document).layers.size() >= STACK::MOST)
    return FOOT::note(FOOT::TOLD, ::LIMIT);
  static_cast<void>(edit(document, [](const PICTURE::Picture &picture) {
    return STACK::added(picture, STACK::blank(picture));
  }));
}

void PIXELS::VIEWS::LAYERS::remove(Whole document, Whole layer) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (PICTURE::layer(picture, layer).facts.locked) {
    FOOT::note(FOOT::TOLD, ::LOCKED);
    return light(document, layer, true);
  }
  static_cast<void>(edit(document, [layer](const PICTURE::Picture &picture) {
    return STACK::removed(picture, layer);
  }));
}

void PIXELS::VIEWS::LAYERS::adds() {
  if (GUI::GET::clicked(GET::page(), ADD) && DOCUMENTS::GET::front() != 0)
    add(DOCUMENTS::GET::front());
}
