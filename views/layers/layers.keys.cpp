// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.copies.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Act;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace NATIVE = INPUT::KEYS;

constexpr STRING::Hot AREA = "Layers";
constexpr Whole RENAME = 2;

template <void (*ACT)(Whole)>
auto acted() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (front != 0) ACT(front);
  return front != 0;
}

template <Integer UP>
void chosen(Whole document) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  LAYERS::aim(document, PICTURE::STACK::beside(picture, picture.aimed, UP));
}

void renamed(Whole document) {
  LAYERS::rename(document, DOCUMENTS::GET::picture(document).aimed);
}

void turned(Whole document) {
  const Whole aimed = DOCUMENTS::GET::picture(document).aimed;
  static_cast<void>(LAYERS::change(document, aimed, [](PICTURE::Facts &facts) {
    facts.shown = !facts.shown;
  }));
}

auto lettered(STRING::Hot act, Char letter, Flag shift = true) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(letter), .control = true, .shift = shift}};
}

auto paged(STRING::Hot act, NATIVE::Action action) -> KEYS::Row {
  return {
    .area = ::AREA, .act = act, .chord = {.action = action}, .repeats = true};
}

const KEYS::Row NAMED = {
  .area = ::AREA,
  .act = "Rename",
  .chord = {.action = NATIVE::HOTKEY, .code = ::RENAME}};

const Act ACTS[] = {
  {::lettered("New layer", 'N'), ::acted<LAYERS::add>, true},
  {::lettered("Show or hide", 'L'), ::acted<::turned>, true},
  {::lettered(LAYERS::DUPLICATE, 'D'), ::acted<LAYERS::duplicate>, true},
  {::lettered(LAYERS::MERGE, 'E', false), ::acted<LAYERS::merge>, true},
  {::lettered(LAYERS::PASTE, 'V'), ::acted<LAYERS::paste>, true},
  {::NAMED, ::acted<::renamed>, true},
  {::paged("Layer above", NATIVE::PRIOR), ::acted<::chosen<1>>},
  {::paged("Layer below", NATIVE::NEXT), ::acted<::chosen<-1>>}};

const Flag filed = std::ranges::all_of(
  ::ACTS, [](const Act &act) { return HEARING::offer(act); });

}  // namespace
