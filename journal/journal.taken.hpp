// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.parts.hpp"
#include "journal.read.hpp"

namespace PIXELS::JOURNAL::PARTS {

struct Taking {
  Reading &reading;
  BYTES::Body &body;
  Known known;
};

auto taken(Taking &taking, const PICTURE::Picture &before) -> PICTURE::Picture;

void layers(
  Taking &taking, const PICTURE::Picture &before, PICTURE::Picture &after);

void aim(PICTURE::Picture &picture, Whole layer);

auto tile(Taking &taking) -> PICTURE::Tile;

auto table(Taking &taking) -> PICTURE::Tiles;

auto mask(Taking &taking) -> PICTURE::Selection;

auto piece(Taking &taking) -> std::shared_ptr<const PICTURE::Piece>;

auto agreed(const PICTURE::Picture &picture) -> Flag;

auto size(BYTES::Body &body) -> PICTURE::Size;

auto name(BYTES::Body &body) -> String;

}  // namespace PIXELS::JOURNAL::PARTS
