// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "../palette.hpp"
#include "../picture.hpp"

namespace PIXELS::TOOLS::RECOLOUR {

struct Count {
  Whole open = 0, kept = 0;
  auto operator==(const Count &) const -> Flag = default;
};

struct Wearer {
  PICTURE::Tile tile;
  PICTURE::Rows rows{};
  Whole pixels = 0;
  Flag open = false;
};

struct Seat {
  Whole layer = 0;
  Whole tile = 0, wearer = 0;
};

struct Found {
  PICTURE::Picture picture;
  PALETTE::Colour worn;
  Whole layer = 0, tile = 0;
  Map<const PICTURE::Pixels *, Whole> met;
  Vector<Wearer> wearers;
  Vector<Seat> seats;
  Vector<Whole> places;
  Count count;
};

auto begin(const PICTURE::Picture &picture, PALETTE::Colour worn) -> Found;

auto turn(Found &found, Whole tiles) -> Flag;

auto tile(const Wearer &wearer, PALETTE::Colour colour) -> PICTURE::Tile;

struct Laid {
  Flag open = false;
  PICTURE::Tile tile;
  PALETTE::Colour colour;
  Whole when = 0;
};

struct Trial {
  std::shared_ptr<const Found> found;
  Vector<Laid> laid;
  PICTURE::Picture picture;
  Whole turns = 0;
  PALETTE::Colour colour;
  Flag whole = false;
};

auto begin(std::shared_ptr<const Found> found) -> Trial;

auto turn(
  Trial &trial, PALETTE::Colour colour, const Vector<PICTURE::Window> &seen,
  Whole tiles) -> Flag;

struct Work {
  Trial trial;
  PALETTE::Colour colour;
  PALETTE::Palette after;
  PICTURE::Edit edit;
};

auto begin(Trial trial, PALETTE::Colour colour, PALETTE::Palette after) -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto done(Work &work) -> PICTURE::Edit;

}  // namespace PIXELS::TOOLS::RECOLOUR
