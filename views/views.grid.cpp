// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.grid.hpp"

#include <array>
#include <utility>

#include "../session.hpp"
#include "../viewport.hpp"
#include "split/split.hpp"
#include "views.frame.hpp"
#include "views.regions.hpp"
#include "views.steps.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Lattice;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "grid";

struct Trial {
  Whole document = 0;
  Lattice cell;
  Flag loose = false;
};
Trial trial;

std::array<GRID::Shown, SPLIT::REGIONS> regions;

void landed() {
  if (!::trial.loose || !DOCUMENTS::ready(::trial.document)) return;
  const auto [document, cell, loose] = std::exchange(::trial, {});
  const PICTURE::Picture &before = DOCUMENTS::GET::picture(document);
  PICTURE::Picture after = before;
  after.cell = cell;
  static_cast<void>(DOCUMENTS::apply(
    document, PICTURE::edit(PICTURE::GRIDDED, before, std::move(after))));
}

void closed(Whole document) {
  if (::trial.document == document) ::trial = {};
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::landed}) &&
  DOCUMENTS::offer({.name = ::NAME, .closed = ::closed}) &&
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME,
      .rank = STEPS::PULL,
      .escape = GRID::drop,
      .stands = GRID::GET::pulled});

}  // namespace

void PIXELS::VIEWS::GRID::show(Whole region, const Shown &shown) {
  if (region < SPLIT::REGIONS) ::regions[region] = shown;
}

void PIXELS::VIEWS::GRID::pull(Whole document, const Lattice &cell) {
  if (DOCUMENTS::GET::stands(document))
    ::trial = {document, VIEWPORT::GRID::held(cell)};
}

void PIXELS::VIEWS::GRID::land() {
  ::trial.loose = GET::pulled();
  ::landed();
}

auto PIXELS::VIEWS::GRID::drop() -> Flag {
  return std::exchange(::trial, {}).document != 0;
}

auto PIXELS::VIEWS::GRID::GET::shown(Whole region) -> Shown {
  return region < SPLIT::REGIONS ? ::regions[region] : Shown{};
}

auto PIXELS::VIEWS::GRID::GET::drawn(Whole region) -> Shown {
  const Whole step = VIEWPORTS::GET::standing(region).step;
  const Lattice cell = lattice(REGIONS::GET::document(region));
  const auto [pixels, cells] = shown(region);
  return {
    pixels && VIEWPORT::GRID::pixels(step),
    cells && VIEWPORT::GRID::cells(cell, step)};
}

auto PIXELS::VIEWS::GRID::GET::lattice(Whole document) -> Lattice {
  if (pulled() && ::trial.document == document) return ::trial.cell;
  return VIEWPORT::GRID::held(DOCUMENTS::GET::picture(document).cell);
}

auto PIXELS::VIEWS::GRID::GET::pulled() -> Flag {
  return ::trial.document != 0;
}
