// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../disk.hpp"
#include "../session.hpp"
#include "../work.hpp"
#include "views.fill.internal.hpp"
#include "views.foot.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using FILL::asked;
using Made = std::shared_ptr<TOOLS::FILL::Work>;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot FILLING = "note.filling", OUTSIDE = "note.outside";
constexpr Whole SHARE = 64;

void landed(Whole document, const Made &work) {
  const auto found = asked().find(document);
  if (found == asked().end() || found->second.work != work) return;
  const Whole laid = work->laid;
  const DOCUMENTS::Answer answer =
    DOCUMENTS::apply(document, TOOLS::FILL::done(*work));
  if (answer == DOCUMENTS::STALE || answer == DOCUMENTS::WAIT)
    return void(found->second.work = nullptr);
  FILL::tell(
    {answer == DOCUMENTS::LAID ? laid : 0, found->second.frames,
     DISK::GET::clock() - found->second.since});
  asked().erase(found);
}

void dropped(Whole document, const Made &work) {
  const auto found = asked().find(document);
  if (found != asked().end() && found->second.work == work)
    asked().erase(found);
}

auto job(Whole document, const Made &work) -> WORK::Job {
  return {
    .turn = [work] { return TOOLS::FILL::turn(*work, ::SHARE); },
    .land = [document, work] { ::landed(document, work); },
    .drop = [document, work] { ::dropped(document, work); }};
}

auto allowed(Whole document, PICTURE::Cell at) -> Flag {
  if (!DOCUMENTS::free(document)) return false;
  const auto &selection = DOCUMENTS::GET::picture(document).selection;
  if (!selection || PICTURE::chosen(*selection, at)) return true;
  FOOT::note(FOOT::TOLD, ::OUTSIDE);
  return false;
}

}  // namespace

void PIXELS::VIEWS::FILL::begin(Whole document) {
  Asked &now = asked().at(document);
  if (!::allowed(document, now.at)) return void(asked().erase(document));
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  now.work = std::make_shared<TOOLS::FILL::Work>(
    TOOLS::FILL::begin(picture, now.at, now.choice, now.colour));
  const Made work = now.work;
  if (TOOLS::FILL::turn(*work, ::SHARE)) return ::landed(document, work);
  if (!WORK::ACTS::ask({document, ::FILLING, ::job(document, work)}))
    now.work = nullptr;
}
