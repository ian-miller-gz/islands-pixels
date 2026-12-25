// SPDX-License-Identifier: AGPL-3.0-or-later
#include "disk.beside.hpp"
#include "disk.system.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::DISK;

constexpr STRING::Hot ENDING = ".new";
constexpr Whole TRIES = 8;

auto made(const Beside &beside) -> String { return beside.path + ::ENDING; }

auto taken(Beside &beside) -> Flag {
  const String name = ::made(beside);
  beside.answer = SYSTEM::open(name, SYSTEM::MAKING, beside.handle);
  if (beside.answer == DONE) beside.answer = SYSTEM::lock(beside.handle);
  if (beside.answer != DONE) return true;
  if (SYSTEM::same(beside.handle, name)) return true;
  beside.answer = HELD;
  return false;
}

void refused(Beside &beside, Answer answer) {
  drop(beside);
  beside.answer = answer;
}

}  // namespace

auto PIXELS::DISK::begin(const String &path) -> Beside {
  Beside beside = {.path = path};
  for (Whole turn = 0; turn < ::TRIES && !::taken(beside); ++turn)
    SYSTEM::close(beside.handle);
  if (beside.answer != DONE) {
    SYSTEM::close(beside.handle);
    return beside;
  }
  if (const Answer answer = SYSTEM::cut(beside.handle, 0))
    ::refused(beside, answer);
  else
    SYSTEM::permit(beside.handle, path);
  return beside;
}

auto PIXELS::DISK::add(Beside &beside, const Vector<Byte> &bytes) -> Answer {
  if (beside.answer != DONE) return beside.answer;
  if (beside.handle == SHUT) return BROKEN;
  const Answer answer =
    SYSTEM::write(beside.handle, bytes.data(), bytes.size());
  if (answer != DONE) ::refused(beside, answer);
  return beside.answer;
}

auto PIXELS::DISK::done(Beside &beside, Flag synced) -> Answer {
  if (beside.answer != DONE) return beside.answer;
  if (beside.handle == SHUT) return BROKEN;
  Answer answer = synced ? SYSTEM::sync(beside.handle) : DONE;
  if (answer == DONE) answer = rename(::made(beside), beside.path);
  if (answer != DONE) ::refused(beside, answer);
  if (answer == DONE && synced) SYSTEM::settle(beside.path);
  SYSTEM::close(beside.handle);
  return beside.answer;
}

void PIXELS::DISK::drop(Beside &beside) {
  if (beside.handle == SHUT) return;
  static_cast<void>(remove(::made(beside)));
  SYSTEM::close(beside.handle);
}

auto PIXELS::DISK::replace(
  const String &path, const Vector<Byte> &bytes, Flag synced) -> Answer {
  Beside beside = begin(path);
  if (const Answer refused = add(beside, bytes)) return refused;
  return done(beside, synced);
}
