// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.bytes.hpp"

namespace PIXELS::JOURNAL {

enum Way { ONE, OWN, PLAIN };

constexpr Whole DEEP = sizeof(PICTURE::Colour);
constexpr Whole PLACES = PICTURE::SIDE * PICTURE::SIDE;

void tile(Bytes &out, const PICTURE::Pixels &pixels);

auto tile(BYTES::Body &body) -> PICTURE::Tile;

void mask(Bytes &out, const PICTURE::Mask &mask);

auto mask(BYTES::Body &body) -> PICTURE::Selection;

void runs(Bytes &out, const Byte *bytes, Whole count);

void runs(BYTES::Body &body, Byte *bytes, Whole count);

}  // namespace PIXELS::JOURNAL
