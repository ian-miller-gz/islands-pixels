// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "session.guard.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::GUARD;

auto placed(const Writing &writing) -> String {
  return writing.folder + "/" + writing.file;
}

auto started(const Writing &writing) -> Integer {
  Integer began = DISK::GET::now();
  for (const Found &found : list())
    if (found.number == writing.head.number)
      began = std::max(began, found.began + 1);
  return began;
}

auto made(Writing &writing) -> DISK::Answer {
  if (const DISK::Answer refused = DISK::ready(writing.folder)) return refused;
  JOURNAL::Head &head = writing.head;
  head.began = ::started(writing);
  const String file = named(head.number, head.began, JOURNAL::OPEN);
  if (
    const DISK::Answer refused =
      DISK::open(writing.folder + "/" + file, writing.disk))
    return refused;
  writing.file = file;
  writing.pen =
    JOURNAL::begin(head, std::exchange(writing.picture, {}), writing.standing);
  return DISK::DONE;
}

auto laid(Writing &writing) -> DISK::Answer {
  JOURNAL::Bytes bytes;
  const Flag last = JOURNAL::turn(writing.pen, bytes);
  if (const DISK::Answer refused = DISK::append(writing.disk, bytes))
    return refused;
  writing.bytes += bytes.size();
  if (!last) return DISK::DONE;
  writing.written = writing.edits;
  if (const DISK::Answer refused = DISK::sync(writing.disk)) return refused;
  writing.until = DISK::GET::clock();
  writing.whole = writing.synced = true;
  return DISK::DONE;
}

}  // namespace

auto PIXELS::SESSION::GUARD::written(Writing &writing) -> Flag {
  if (writing.file.empty()) writing.answer = ::made(writing);
  if (writing.answer != DISK::DONE) return true;
  for (Act &act : std::exchange(writing.acts, {}))
    std::visit(
      [&](auto &one) { JOURNAL::add(writing.pen, std::move(one)); }, act);
  writing.answer = ::laid(writing);
  return writing.whole || writing.answer != DISK::DONE;
}

auto PIXELS::SESSION::GUARD::ended(Ending &ending) -> Flag {
  Writing &writing = *ending.writing;
  const Flag owed = !writing.whole && writing.answer == DISK::DONE;
  if (!ending.gone && owed && !written(writing)) return false;
  const String path = ::placed(writing);
  const JOURNAL::Head &head = writing.head;
  if (writing.file.empty()) return true;
  if (ending.gone)
    static_cast<void>(DISK::remove(path));
  else if (ending.cause != JOURNAL::OPEN)
    static_cast<void>(DISK::rename(
      path,
      writing.folder + "/" + named(head.number, head.began, ending.cause)));
  DISK::close(writing.disk);
  return true;
}
