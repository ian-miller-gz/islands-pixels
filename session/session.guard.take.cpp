// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "session.guard.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::GUARD;

auto locked(const String &path, Whole bytes, DISK::File &disk) -> Flag {
  DISK::Stand stand;
  if (DISK::stand(path, stand) != DISK::DONE) return false;
  if (DISK::open(path, disk) != DISK::DONE) return false;
  if (DISK::stand(path, stand) == DISK::DONE && stand.size == bytes)
    return true;
  DISK::close(disk);
  return false;
}

void left(const Held &writing) {
  if (writing) DISK::close(writing->disk);
}

}  // namespace

auto PIXELS::SESSION::GUARD::take(
  const String &file, JOURNAL::Read read, const DOCUMENTS::Origin &origin)
  -> Whole {
  if (read.picture.layers.empty() || !read.pen.track.begun) return 0;
  const auto writing = std::make_shared<Writing>();
  writing->folder = GET::folder();
  writing->file = file;
  const String path = writing->folder + "/" + file;
  if (!::locked(path, read.bytes, writing->disk)) return 0;
  if (read.good < read.bytes)
    writing->answer = DISK::cut(writing->disk, read.good);
  writing->head = std::move(read.head);
  writing->pen = std::move(read.pen);
  writing->bytes = read.good;
  writing->whole = writing->synced = true;
  standing().arriving = writing;
  return DOCUMENTS::open(
    std::move(read.picture), origin, std::move(read.history));
}

void PIXELS::SESSION::GUARD::turn() {
  WORK::turn(standing().desk);
  static_cast<void>(asked());
}

void PIXELS::SESSION::GUARD::finish() {
  Standing &all = standing();
  WORK::settle(all.desk);
  for (Guarded &one : all.documents) one.after = 0.0f;
  while (asked()) WORK::settle(all.desk);
  WORK::close(all.desk);
  for (const Guarded &one : all.documents) ::left(one.writing);
  for (const Ending &ending : all.endings) ::left(ending.writing);
  all.documents.clear();
  all.endings.clear();
}
