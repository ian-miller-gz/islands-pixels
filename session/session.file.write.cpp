// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.file.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::FILING;

auto barred(const Saving &saving) -> Answer {
  DISK::Stand found;
  if (DISK::stand(saving.own, found) != DISK::DONE) return DONE;
  if (found.folder) return UNWRITABLE;
  if (saving.asked.replace) return DONE;
  if (!saving.had || !saving.same) return STANDS;
  const Flag alike =
    found.size == saving.known.size && found.time == saving.known.time;
  return alike ? DONE : CHANGED;
}

auto begun(Saving &saving) -> Flag {
  saving.begun = true;
  saving.answer = ::barred(saving);
  if (saving.answer != DONE) return true;
  saving.beside = beside(saving.own);
  saving.answer = answered(saving.beside.answer);
  return saving.answer != DONE;
}

}  // namespace

auto PIXELS::SESSION::FILING::turn(Saving &saving) -> Flag {
  if (!saving.begun) return ::begun(saving);
  JOURNAL::Bytes bytes;
  const Flag last = JOURNAL::turn(saving.pen, bytes);
  DISK::Answer answer = DISK::add(saving.beside, bytes);
  if (answer == DISK::DONE && !last) return false;
  if (answer == DISK::DONE)
    answer = DISK::done(saving.beside, true);
  else
    DISK::drop(saving.beside);
  if (answer == DISK::DONE) answer = DISK::stand(saving.own, saving.stand);
  saving.answer = answered(answer);
  return true;
}
