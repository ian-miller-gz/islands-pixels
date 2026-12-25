// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/input.hpp>

#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot CROP = "layers.naming";
constexpr Float NOTCH = 3.0f;

struct Naming {
  Whole document = 0, layer = 0, first = 0;
};
Naming now;

auto closed() -> String {
  const GUI::Handle page = LAYERS::GET::page();
  ::now = {};
  if (GUI::GET::editing(page) == LAYERS::FIELD) GUI::edit(page, "");
  GUI::set(page, ::CROP, GUI::Visibility{false});
  return PICTURE::STACK::typed(String(GUI::GET::text(page, LAYERS::FIELD)));
}

void taken() {
  if (::now.document == 0) return;
  const auto [document, layer, first] = ::now;
  const String name = ::closed();
  if (name.empty() || !DOCUMENTS::GET::stands(document)) return;
  static_cast<void>(LAYERS::change(
    document, layer, [name](PICTURE::Facts &facts) { facts.name = name; }));
}

auto rolled(GUI::Handle page) -> Flag {
  const Float turns = INPUT::GET::pointer().wheel;
  if (turns == 0.0f || GUI::GET::hover(page) != LAYERS::FIELD) return false;
  const Float first = Float(GUI::GET::first(page, LAYERS::LIST));
  const Float moved = std::max(first - turns * ::NOTCH, 0.0f);
  GUI::set(page, LAYERS::LIST, GUI::Scroll{Whole(moved)});
  return true;
}

auto escaped(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (::now.document == 0 || struck.code != INPUT::KEYS::ESCAPE)
    return HEARING::PASSED;
  static_cast<void>(::closed());
  return HEARING::TAKEN;
}

const Flag filed =
  HEARING::offer(
    HEARING::Gate{
      .name = LAYERS::FIELD, .rank = HEARING::CELL, .hear = ::escaped}) &&
  FACE::offer(FACE::Stay{.name = LAYERS::FIELD, .left = ::taken});

}  // namespace

void PIXELS::VIEWS::LAYERS::rename(Whole document, Whole layer) {
  ::taken();
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (PICTURE::place(picture, layer) == NONE) return;
  if (!PIECE::GET::idle(document)) return;
  const GUI::Handle page = GET::page();
  const String name = PICTURE::layer(picture, layer).facts.name;
  reveal(document, layer);
  ::now = {document, layer, GUI::GET::first(page, LIST)};
  GUI::set(page, ::CROP, GUI::Visibility{true});
  GUI::set(page, FIELD, GUI::Text{name});
  GUI::edit(page, FIELD);
  GUI::set(page, FIELD, GUI::Caret{name.size(), 0});
}

void PIXELS::VIEWS::LAYERS::naming() {
  if (::now.document == 0) return;
  const GUI::Handle page = GET::page();
  const Flag open = GUI::GET::seated(page) &&
                    GUI::GET::editing(page) == FIELD &&
                    !GUI::GET::committed(page, FIELD);
  const Flag moved = GUI::GET::first(page, LIST) != ::now.first;
  const Flag left = ::now.document != DOCUMENTS::GET::front();
  if (!open || moved || left || ::rolled(page)) ::taken();
}

auto PIXELS::VIEWS::LAYERS::named() -> Whole { return ::now.layer; }
