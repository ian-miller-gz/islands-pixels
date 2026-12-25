// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../cartridge.hpp"
#include "picture.mask.hpp"

namespace PIXELS::PICTURE {

constexpr Whole LAYERS = 256;

enum Blend { NORMAL, MULTIPLY, SCREEN, OVERLAY, DARKEN, LIGHTEN };

struct Facts {
  String name;
  Flag shown = true, locked = false;
  Channel opacity = PALETTE::WHOLE;
  Blend blend = NORMAL;
  auto operator==(const Facts &) const -> Flag = default;
};

struct Layer {
  Whole number = 0;
  Facts facts;
  Tiles tiles;
};

struct Hole {
  Tiles tiles;
  Selection selection;
};

struct Piece {
  Tiles tiles;
  Selection mask;
  Whole layer = 0;
  Integer x = 0, y = 0;
  Flag flipped = false;
  Whole quarters = 0, scale = 1;
  Flag cover = false;
  Flag chosen = true;
  Flag moved = false;
  Hole hole;
};

struct Picture {
  Size size;
  Lattice cell;
  Vector<Layer> layers;
  Whole aimed = 1;
  Whole next = 2;
  Selection selection;
  std::shared_ptr<const Piece> piece;
  PALETTE::Palette palette;
};

auto create(Size size) -> Picture;

auto place(const Picture &picture, Whole layer) -> Whole;

auto layer(const Picture &picture, Whole layer) -> const Layer &;

struct Bar {
  Whole layer = NONE;
  Flag hidden = false, locked = false;
};

auto barred(const Picture &picture, Whole layer) -> Bar;

}  // namespace PIXELS::PICTURE
