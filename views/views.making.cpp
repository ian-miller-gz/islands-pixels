// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.making.hpp"

#include <utility>

#include "../work.hpp"

auto PIXELS::VIEWS::MAKING::begin(Whole document, Work work) -> Flag {
  auto &[note, large, turn, land, drop] = work;
  if (!large && turn()) {
    land();
    return true;
  }
  return WORK::ACTS::ask(
    {document,
     note,
     {.turn = std::move(turn),
      .land = std::move(land),
      .drop = std::move(drop)}});
}

auto PIXELS::VIEWS::MAKING::halt(Whole document) -> Flag {
  return WORK::ACTS::halt(document);
}

auto PIXELS::VIEWS::MAKING::GET::busy(Whole document) -> Flag {
  return WORK::ACTS::GET::busy(document);
}
