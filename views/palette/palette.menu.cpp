// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/input.hpp>

#include "../../text.hpp"
#include "palette.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole NEW = 20, RENAME = 50, MACHINE = 60;
constexpr Whole WORN = 130, COPY = 140, PASTE = 150;

void copied() {
  INPUT::CLIPBOARD::write(
    PIXELS::PALETTE::HEX::written(VIEWS::PALETTE::shown()));
}

void pasted() {
  VIEWS::PALETTE::paste(DOCUMENTS::GET::front(), INPUT::CLIPBOARD::read());
}

template <void (*ACT)(Whole)>
void acted() {
  ACT(DOCUMENTS::GET::front());
}

auto idle() -> Flag { return PIECE::GET::idle(DOCUMENTS::GET::front()); }

auto filled() -> Flag { return !VIEWS::PALETTE::shown().swatches.empty(); }

auto row(
  STRING::Hot id, Whole rank, void (*act)(), auto (*able)()->Flag = nullptr)
  -> MENU::Row {
  return {
    .menu = VIEWS::PALETTE::PAGE,
    .id = id,
    .rank = rank,
    .act = act,
    .able = able};
}

const MENU::Row ROWS[] = {
  ::row("swatches.new", ::NEW, ::acted<VIEWS::PALETTE::begin>),
  ::row("swatches.worn", ::WORN, ::acted<VIEWS::PALETTE::wear>, ::idle),
  ::row("swatches.rename", ::RENAME, ::acted<VIEWS::PALETTE::rename>),
  ::row("swatches.machine", ::MACHINE, VIEWS::PALETTE::machines),
  ::row("swatches.copy", ::COPY, ::copied, ::filled),
  ::row("swatches.paste", ::PASTE, ::pasted)};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

}  // namespace
