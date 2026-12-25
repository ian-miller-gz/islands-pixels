// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.order.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LAYERS::Way;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace STACK = PICTURE::STACK;

constexpr Whole FOURTH = 40, FIFTH = 50, SIXTH = 60, SEVENTH = 70;

template <Way WAY>
void acted() {
  LAYERS::move(DOCUMENTS::GET::front(), WAY);
}

template <Way WAY>
auto able() -> Flag {
  return LAYERS::moves(DOCUMENTS::GET::front(), WAY);
}

template <Way WAY>
auto row(STRING::Hot id, Whole rank, STRING::Hot key = "") -> MENU::Row {
  return {
    .menu = LAYERS::ROW,
    .id = id,
    .rank = rank,
    .act = ::acted<WAY>,
    .able = ::able<WAY>,
    .key = key};
}

const MENU::Row ROWS[] = {
  ::row<LAYERS::UP>("layer.up", ::FOURTH, LAYERS::RISE),
  ::row<LAYERS::DOWN>("layer.down", ::FIFTH, LAYERS::SINK),
  ::row<LAYERS::TOP>("layer.top", ::SIXTH),
  ::row<LAYERS::BOTTOM>("layer.bottom", ::SEVENTH)};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

auto wanted(const PICTURE::Picture &picture, Way way) -> Whole {
  const Whole row = STACK::row(picture, picture.aimed);
  const Whole last = picture.layers.size() - 1;
  const Whole ends[] = {
    row == 0 ? 0 : row - 1, std::min(row + 1, last), 0, last};
  return ends[way];
}

}  // namespace

auto PIXELS::VIEWS::LAYERS::moves(Whole document, Way way) -> Flag {
  if (!DOCUMENTS::GET::stands(document)) return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  return PIECE::GET::idle(document) &&
         ::wanted(picture, way) != STACK::row(picture, picture.aimed);
}

void PIXELS::VIEWS::LAYERS::move(Whole document, Way way) {
  if (!moves(document, way)) return;
  static_cast<void>(edit(document, [way](const PICTURE::Picture &picture) {
    return STACK::moved(picture, picture.aimed, ::wanted(picture, way));
  }));
}
