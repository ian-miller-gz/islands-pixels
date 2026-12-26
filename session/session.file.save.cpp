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

void begin(const Asked &asked);

void landed(const Saving &saving) {
  Standing &all = standing();
  const Whole document = saving.asked.document;
  if (saving.answer == DONE && DOCUMENTS::GET::stands(document)) {
    DOCUMENTS::rename(document, saving.origin);
    GUARD::saved(document, saving.standing, saving.stand);
  }
  std::erase(all.saving, document);
  land({SAVED, saving.answer, document, saving.asked.path});
  const auto next = std::ranges::find(all.waiting, document, &Asked::document);
  if (next == all.waiting.end()) return;
  const Asked asked = *next;
  all.waiting.erase(next);
  ::begin(asked);
}

void begin(const Asked &asked) {
  const auto saving = created(asked);
  FILING::begin(SAVED);
  standing().saving.push_back(asked.document);
  WORK::SAVES::ask(
    {.turn = [saving] { return FILING::turn(*saving); },
     .land = [saving] { ::landed(*saving); },
     .drop = nullptr});
}

}  // namespace

auto PIXELS::SESSION::FILING::created(const Asked &asked)
  -> std::shared_ptr<Saving> {
  const auto &[number, origin, picture, history] =
    DOCUMENTS::GET::document(asked.document);
  const auto saving = std::make_shared<Saving>();
  saving->asked = asked;
  saving->own = DISK::followed(asked.path);
  saving->had = !origin.path.empty();
  saving->same = !saving->had || DISK::followed(origin.path) == saving->own;
  saving->origin = {
    std::filesystem::path(asked.path).stem().string(), asked.path,
    saving->same ? origin.number : DOCUMENTS::drawn()};
  saving->known = GUARD::GET::own(asked.document).file;
  saving->standing = HISTORY::standing(history);
  saving->pen = JOURNAL::whole(
    picture,
    {.number = saving->origin.number,
     .name = saving->origin.name,
     .path = asked.path,
     .size = picture.size,
     .began = DISK::GET::now(),
     .standing = saving->standing},
    saving->standing);
  return saving;
}

void PIXELS::SESSION::FILING::save(
  Whole document, const String &path, Flag replace) {
  if (!DOCUMENTS::GET::stands(document)) return;
  const Asked asked{document, ended(path, ENDING), replace};
  if (!GET::saving(document)) return ::begin(asked);
  Vector<Asked> &waiting = standing().waiting;
  std::erase_if(waiting, [&](const Asked &one) {
    return one.document == document && one.path == asked.path;
  });
  waiting.push_back(asked);
}
