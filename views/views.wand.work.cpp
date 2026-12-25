// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "../disk.hpp"
#include "../session.hpp"
#include "../work.hpp"
#include "views.foot.hpp"
#include "views.wand.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using WAND::Asked;
using WAND::asked;
using Made = std::shared_ptr<TOOLS::WAND::Work>;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SELECTING = "note.selecting", HIDDEN = "note.hidden";
constexpr Whole SHARE = 64;

auto stale(Whole document, const Asked &now) -> Flag {
  return !PICTURE::none(
    {PICTURE::SELECTED, DOCUMENTS::GET::picture(document), now.read});
}

void landed(Whole document, const Made &work) {
  const auto found = asked().find(document);
  if (found == asked().end() || found->second.work != work) return;
  if (::stale(document, found->second))
    return void(found->second.work = nullptr);
  const Asked now = std::move(asked().extract(found).mapped());
  SELECTION::take(document, TOOLS::WAND::done(*work), now.join);
  WAND::tell({now.frames, DISK::GET::clock() - now.since});
}

void dropped(Whole document, const Made &work) {
  const auto found = asked().find(document);
  if (found != asked().end() && found->second.work == work)
    asked().erase(found);
}

auto job(Whole document, const Made &work) -> WORK::Job {
  return {
    .turn = [work] { return TOOLS::WAND::turn(*work, ::SHARE); },
    .land = [document, work] { ::landed(document, work); },
    .drop = [document, work] { ::dropped(document, work); }};
}

auto seen(const PICTURE::Picture &picture, const Asked &now) -> Flag {
  if (PICTURE::seat(picture.size, now.at) == NONE) return false;
  if (now.choice.shown || !PICTURE::barred(picture, now.layer).hidden)
    return true;
  FOOT::note(FOOT::TOLD, ::HIDDEN);
  return false;
}

}  // namespace

void PIXELS::VIEWS::WAND::begin(Whole document) {
  Asked &now = asked().at(document);
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (now.grey) SELECTION::none(document);
  if (now.grey || !::seen(picture, now)) return void(asked().erase(document));
  now.read = picture;
  now.read.aimed = now.layer;
  now.work = std::make_shared<TOOLS::WAND::Work>(
    TOOLS::WAND::begin(now.read, now.at, now.choice));
  const Made work = now.work;
  if (TOOLS::WAND::turn(*work, ::SHARE)) return ::landed(document, work);
  if (!WORK::ACTS::ask({document, ::SELECTING, ::job(document, work)}))
    now.work = nullptr;
}

auto PIXELS::VIEWS::WAND::withdraw(Whole document) -> Flag {
  const auto found = asked().extract(document);
  if (found.empty()) return false;
  if (found.mapped().work) static_cast<void>(WORK::ACTS::halt(document));
  return true;
}
