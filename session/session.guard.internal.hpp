// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>
#include <variant>

#include "../work.hpp"
#include "session.guard.hpp"

namespace PIXELS::SESSION::GUARD {

using Act = std::variant<JOURNAL::Step, JOURNAL::Walk>;

struct Writing {
  String folder, file;
  JOURNAL::Head head;
  PICTURE::Picture picture;
  Whole standing = 0;
  Vector<Act> acts;
  JOURNAL::Pen pen;
  DISK::File disk;
  Whole edits = 0;
  Float since = 0.0f;
  Float until = 0.0f;
  Whole bytes = 0, written = 0;
  Flag whole = false;
  Flag synced = false;
  DISK::Answer answer = DISK::DONE;
};
using Held = std::shared_ptr<Writing>;

struct Guarded {
  Whole document = 0;
  JOURNAL::Cause cause = JOURNAL::OPEN;
  Whole filed = 0;
  DISK::Stand file;
  Flag worked = false;
  Held writing;
  Vector<Act> owed;
  Float since = 0.0f, after = 0.0f;
  State state;
};

struct Ending {
  Whole document = 0;
  Held writing;
  JOURNAL::Cause cause = JOURNAL::OPEN;
  Flag gone = false;
  Flag waits = false;
  Vector<Act> owed;
};

struct Standing {
  Vector<Guarded> documents;
  Vector<Ending> endings;
  Held arriving;
  WORK::Desk desk{true};
};

auto standing() -> Standing &;

auto found(Whole document) -> Guarded *;

auto begun(const Guarded &guarded) -> Held;

auto begun(
  const Guarded &guarded, const PICTURE::Picture &picture, Whole standing)
  -> Held;

auto written(Writing &writing) -> Flag;

auto ended(Ending &ending) -> Flag;

auto asked() -> Flag;

auto named(Whole number, Integer began, JOURNAL::Cause cause) -> String;

}  // namespace PIXELS::SESSION::GUARD
