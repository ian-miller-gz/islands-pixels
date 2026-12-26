// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "session.file.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::FILING;

constexpr Whole SIGNED = 64;
constexpr Whole RECORDS = 64;

auto begun(Opening &opening) -> Flag {
  Vector<Byte> bytes;
  DISK::Answer read = DISK::stand(opening.path, opening.stand);
  if (read == DISK::DONE && opening.stand.folder) read = DISK::UNREADABLE;
  if (read == DISK::DONE) read = DISK::head(opening.path, bytes, ::SIGNED);
  if (read == DISK::DONE && !JOURNAL::kept(bytes)) return image(opening), true;
  if (read == DISK::DONE)
    read = DISK::read(opening.path, bytes, JOURNAL::LARGEST);
  opening.answer = answered(read);
  if (read == DISK::LARGE) opening.answer = DAMAGED;
  if (read != DISK::DONE) return true;
  opening.reading = JOURNAL::open(std::move(bytes));
  return false;
}

}  // namespace

auto PIXELS::SESSION::FILING::turn(Opening &opening) -> Flag {
  if (!opening.reading) return ::begun(opening);
  if (!JOURNAL::turn(*opening.reading, ::RECORDS)) return false;
  JOURNAL::Read read = JOURNAL::done(*opening.reading);
  opening.answer = read.health == JOURNAL::WHOLE   ? DONE
                   : read.health == JOURNAL::NEWER ? NEWER
                                                   : DAMAGED;
  opening.picture = std::move(read.picture);
  opening.history = std::move(read.history);
  opening.number = read.head.number;
  return true;
}
