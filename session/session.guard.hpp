// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../disk.hpp"
#include "../journal.hpp"
#include "session.documents.hpp"

namespace PIXELS::SESSION::GUARD {

constexpr Float PERIOD = 0.25f;
constexpr Float AGAIN = 5.0f;

struct State {
  Whole edits = 0, written = 0, synced = 0;
  Whole failed = 0;
  Whole bytes = 0;
  Float longest = 0.0f;
  Flag guarded = false;
  DISK::Answer answer = DISK::DONE;
};

struct Found {
  String file;
  Whole number = 0;
  Integer began = 0;
  JOURNAL::Cause cause = JOURNAL::OPEN;
};

void turn();

void saved(Whole document, Whole standing, const DISK::Stand &stand);

void close(Whole document, JOURNAL::Cause cause);

auto answer(const String &file, JOURNAL::Cause cause) -> DISK::Answer;

auto list() -> Vector<Found>;

auto take(
  const String &file, JOURNAL::Read read, const DOCUMENTS::Origin &origin)
  -> Whole;

void finish();

struct Own {
  Whole standing = 0;
  DISK::Stand file;
  Flag worked = false;
};

namespace GET {

auto own(Whole document) -> Own;

auto state(Whole document) -> State;

auto folder() -> String;

}  // namespace GET

}  // namespace PIXELS::SESSION::GUARD
