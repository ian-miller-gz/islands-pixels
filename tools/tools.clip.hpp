// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::TOOLS::CLIP {

struct Clip {
  PICTURE::Tiles tiles;
  PICTURE::Selection mask;
  PICTURE::Cell from;
  PICTURE::Size size;
  Flag whole = false;
  PICTURE::Facts facts;
};

struct Work {
  PICTURE::Picture picture;
  Vector<Whole> stacked;
  Vector<PICTURE::Patch> laid;
  PICTURE::Tiles source;
  PICTURE::Mask chosen;
  PICTURE::Cell from;
  Whole next = 0;
  Vector<PICTURE::Patch> patches;
  PICTURE::Mask mask;
  Clip clip;
};

auto begin(const PICTURE::Picture &picture, Flag shown) -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto done(Work &work) -> Clip;

auto cleared(const PICTURE::Picture &picture) -> PICTURE::Edit;

auto placed(
  const Clip &clip, PICTURE::Size picture, const PICTURE::Window &seen)
  -> PICTURE::Cell;

auto piece(const Clip &clip, PICTURE::Cell at) -> PICTURE::Piece;

auto taken(const PICTURE::Layer &layer) -> Clip;

auto layered(
  const Clip &clip, PICTURE::Cell at, const PICTURE::Picture &picture)
  -> PICTURE::Layer;

}  // namespace PIXELS::TOOLS::CLIP
