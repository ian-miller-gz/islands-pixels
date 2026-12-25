// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.piece.hpp"

namespace PIXELS::PICTURE::PIECE {

auto plain(const Piece &piece) -> Flag;

auto rows(const Piece &piece, Size picture, Whole tile) -> Rows;

auto colours(const Piece &piece, Size picture, Whole tile) -> Tile;

}  // namespace PIXELS::PICTURE::PIECE
