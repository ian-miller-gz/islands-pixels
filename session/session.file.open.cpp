// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <memory>
#include <utility>

#include "../work.hpp"
#include "session.file.internal.hpp"
#include "session.guard.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::FILING;

auto stood(Opening &opening) -> Whole {
  const Whole number = opening.image ? 0 : lasting(opening.number);
  const Whole document = DOCUMENTS::open(
    std::move(opening.picture),
    {opening.name, opening.image ? "" : opening.path, number},
    std::move(opening.history));
  if (opening.image)
    known(document)->image = opening.path;
  else
    GUARD::saved(
      document, HISTORY::standing(DOCUMENTS::GET::document(document).history),
      opening.stand);
  return document;
}

void landed(Opening &opening) {
  Whole document = holder(opening.path);
  if (document == 0 && opening.answer == DONE) document = ::stood(opening);
  DOCUMENTS::front(document);
  land({OPENED, document == 0 ? opening.answer : DONE, document, opening.path});
}

}  // namespace

auto PIXELS::SESSION::FILING::holder(const String &path) -> Whole {
  const String own = DISK::followed(path);
  for (const Whole document : DOCUMENTS::GET::all()) {
    const String other = FILING::GET::path(document);
    if (!other.empty() && DISK::followed(other) == own) return document;
  }
  return 0;
}

auto PIXELS::SESSION::FILING::lasting(Whole number) -> Whole {
  const Vector<Whole> all = DOCUMENTS::GET::all();
  const Flag borne = std::ranges::any_of(all, [number](Whole document) {
    return DOCUMENTS::GET::document(document).origin.number == number;
  });
  return borne ? 0 : number;
}

void PIXELS::SESSION::FILING::open(const String &path) {
  begin(OPENED);
  const auto opening = std::make_shared<Opening>();
  opening->path = path;
  if (holder(path) != 0) return ::landed(*opening);
  opening->name = std::filesystem::path(path).stem().string();
  WORK::SAVES::ask(
    {.turn = [opening] { return FILING::turn(*opening); },
     .land = [opening] { ::landed(*opening); },
     .drop = nullptr});
}
