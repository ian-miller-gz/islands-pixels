// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>
#include <threads/shared.hpp>

#include "../export.hpp"
#include "session.export.hpp"
#include "session.file.internal.hpp"

namespace PIXELS::SESSION::EXPORT {

struct Wrote {
  String own;
  DISK::Stand stand;
};

struct Making {
  THREADS::Shared<Flag> halted{false};
  THREADS::Shared<Float> done{0.0f};
  Whole document = 0;
  PICTURE::Picture picture;
  Last last;
  String own;
  Flag replace = false;
  Vector<Wrote> wrote;
  DISK::Stand stand;
  Flag begun = false, counted = false, ended = false;
  Whole row = 0;
  Vector<PICTURE::Tile> tiles;
  Vector<PICTURE::Colour> colours;
  PIXELS::EXPORT::PNG::Work work;
  DISK::Beside beside;
  FILING::Answer answer = FILING::DONE;
};
using Held = std::shared_ptr<Making>;

struct Sent {
  Whole document = 0;
  Last last;
  Vector<Wrote> wrote;
};

struct Standing {
  Vector<Sent> sent;
  Vector<Held> making;
};

auto standing() -> Standing &;

auto sent(Whole document) -> Sent *;

auto making(Whole document) -> Held;

auto turn(Making &making) -> Flag;

}  // namespace PIXELS::SESSION::EXPORT
