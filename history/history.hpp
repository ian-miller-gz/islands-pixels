// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PIXELS::HISTORY {

constexpr Whole ROOM = Whole{1} << 30;

struct Entry {
  PICTURE::Edit edit;
  Whole number = 0, bytes = 0;
};

struct History {
  Vector<Entry> entries;
  Whole done = 0;
  Whole base = 0;
  Whole next = 1;
  Whole count = 0;
};

void add(History &history, PICTURE::Edit edit);

auto undo(History &history, PICTURE::Picture &picture) -> const Entry *;

auto redo(History &history, PICTURE::Picture &picture) -> const Entry *;

auto undoable(const History &history) -> Flag;

auto redoable(const History &history) -> Flag;

auto standing(const History &history) -> Whole;

auto weight(const PICTURE::Edit &edit) -> Whole;

}  // namespace PIXELS::HISTORY
