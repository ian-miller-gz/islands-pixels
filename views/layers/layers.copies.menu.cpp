// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../composite.hpp"
#include "../../session.hpp"
#include "layers.copies.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace JOIN = COMPOSITE::JOIN;

constexpr STRING::Hot PICTURED = "picture";
constexpr STRING::Hot ABLE = "paper", IDLE = "paper.idle";
constexpr Whole SECOND = 20, THIRD = 30, EIGHTH = 80, NINTH = 90;
constexpr Whole PASTED = 45;

auto front() -> Whole { return DOCUMENTS::GET::front(); }

template <void (*ACT)(Whole)>
void acted() {
  if (::front() != 0) ACT(::front());
}

auto idle() -> Flag { return ::front() != 0 && PIECE::GET::idle(::front()); }

auto merges() -> Flag {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(::front());
  return ::idle() &&
         JOIN::down(picture, picture.aimed).refusal != JOIN::NOTHING;
}

auto flattens() -> Flag {
  return ::idle() && JOIN::flat(DOCUMENTS::GET::picture(::front())).refusal !=
                       JOIN::NOTHING;
}

auto pastes() -> Flag { return ::idle() && SESSION::CLIPBOARD::GET::held(); }

const Flag filed = MENU::offer(
                     {.menu = LAYERS::ROW,
                      .id = "layer.duplicate",
                      .rank = ::SECOND,
                      .act = ::acted<LAYERS::duplicate>,
                      .able = ::idle,
                      .key = LAYERS::DUPLICATE}) &&
                   MENU::offer(
                     {.menu = LAYERS::ROW,
                      .id = "layer.copy",
                      .rank = ::THIRD,
                      .act = ::acted<LAYERS::copy>,
                      .able = ::idle}) &&
                   MENU::offer(
                     {.menu = LAYERS::ROW,
                      .id = "layer.merge",
                      .rank = ::EIGHTH,
                      .act = ::acted<LAYERS::merge>,
                      .able = ::merges,
                      .key = LAYERS::MERGE}) &&
                   MENU::offer(
                     {.menu = LAYERS::ROW,
                      .id = "layer.flatten",
                      .rank = ::NINTH,
                      .act = ::acted<LAYERS::flatten>,
                      .able = ::flattens}) &&
                   MENU::offer(
                     {.menu = ::PICTURED,
                      .id = "layer.paste",
                      .rank = ::PASTED,
                      .act = ::acted<LAYERS::paste>,
                      .able = ::pastes,
                      .key = LAYERS::PASTE});

}  // namespace

void PIXELS::VIEWS::LAYERS::copies() {
  const GUI::Handle page = GET::page();
  const PICTURE::Picture &picture = shown();
  const Flag none = ::front() == 0;
  const Flag lowest = PICTURE::place(picture, aimed(picture)) == 0;
  GUI::set(page, TWIN, GUI::Style{none ? ::IDLE : ::ABLE});
  GUI::set(page, JOINS, GUI::Style{none || lowest ? ::IDLE : ::ABLE});
  if (GUI::GET::clicked(page, TWIN)) ::acted<duplicate>();
  if (GUI::GET::clicked(page, JOINS)) ::acted<merge>();
}
