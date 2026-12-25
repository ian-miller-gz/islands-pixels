// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "session.guard.hpp"
#include "session.recover.hpp"

namespace PIXELS::SESSION::RECOVER {

constexpr Whole RECORDS = 64;

struct Standing {
  Vector<Entry> entries;
  Vector<String> taken;
  Whole looks = 0;
  Flag ready = false, drawing = false;
};

auto standing() -> Standing &;

struct Looking {
  String folder;
  Vector<Entry> known;
  Flag first = false, begun = false;
  Vector<GUARD::Found> found;
  Whole at = 0;
  Vector<Entry> entries;
};

auto turn(Looking &looking) -> Flag;

auto borne(const String &path) -> Whole;

auto called(const String &name, Vector<String> names) -> String;

struct Loading {
  Entry entry;
  std::shared_ptr<JOURNAL::Reading> reading;
  std::optional<JOURNAL::Read> read;
};

auto turn(Loading &loading) -> Flag;

}  // namespace PIXELS::SESSION::RECOVER
