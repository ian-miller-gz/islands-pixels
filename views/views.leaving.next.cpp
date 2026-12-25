// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <deque>
#include <island/graphics/windows.hpp>

#include "views.leaving.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::VIEWS::LEAVING;

auto works() -> std::deque<Work> & {
  static std::deque<Work> works;
  return works;
}

void ended() {
  const Vector<Whole> dropped = standing().dropped;
  for (const Whole document : DOCUMENTS::GET::all())
    shut(
      document, std::ranges::contains(dropped, document) ? JOURNAL::CLOSED
                                                         : JOURNAL::SAVED);
  GFX::WINDOWS::MAIN::shut();
}

auto written() -> Flag {
  for (const FILE::Landed &one : FILE::GET::landed())
    if (
      one.kind == FILE::SAVED && one.answer == FILE::DONE &&
      one.document == standing().document)
      return true;
  return false;
}

void settled() {
  const auto [document, work, quitting, saving, ending, dropped, passed] =
    standing();
  if (work != nullptr) return work->unsaved() ? void() : onward();
  if (FILE::GET::saving(document)) return;
  const Flag unsaved = FILE::GET::unsaved(document);
  if (unsaved && !::written()) return;
  if (quitting) return onward();
  standing() = {};
  close(document);
}

}  // namespace

auto PIXELS::VIEWS::LEAVING::offer(const Work &work) -> Flag {
  ::works().push_back(work);
  return true;
}

auto PIXELS::VIEWS::LEAVING::standing() -> Standing & {
  static Standing standing;
  return standing;
}

auto PIXELS::VIEWS::LEAVING::stands() -> Flag {
  return standing().document != 0 || standing().work != nullptr;
}

void PIXELS::VIEWS::LEAVING::onward() {
  Standing &now = standing();
  now.saving = false;
  now.document = 0;
  now.work = nullptr;
  for (const Whole document : DOCUMENTS::GET::all()) {
    if (!FILE::GET::unsaved(document)) continue;
    if (std::ranges::contains(now.dropped, document)) continue;
    now.document = document;
    now.saving = FILE::GET::saving(document);
    DOCUMENTS::front(document);
    return now.saving ? void() : ask(document, true);
  }
  for (const Work &work : ::works())
    if (work.unsaved() && !std::ranges::contains(now.passed, &work))
      return now.work = &work, ask(work);
  now.ending = true;
}

void PIXELS::VIEWS::LEAVING::follow() {
  const Standing &now = standing();
  if (now.document != 0 && !DOCUMENTS::GET::stands(now.document))
    return now.quitting ? onward() : stay();
  if (now.saving) ::settled();
  const Flag idle = FILE::GET::working(FILE::SAVED) == 0 &&
                    FILE::GET::working(FILE::EXPORTED) == 0;
  if (now.ending && idle) ::ended();
}
