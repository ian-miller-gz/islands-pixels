// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "../disk.hpp"
#include "../session.hpp"
#include "../work.hpp"
#include "views.fill.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

FILL::Choice chosen;
FILL::Told last;

}  // namespace

auto PIXELS::VIEWS::FILL::asked() -> Map<Whole, Asked> & {
  static Map<Whole, Asked> rows;
  return rows;
}

void PIXELS::VIEWS::FILL::choose(const Choice &choice) {
  ::chosen = choice;
  ::chosen.tolerance = std::min(choice.tolerance, TOOLS::FILL::MOST);
}

void PIXELS::VIEWS::FILL::press(
  Whole document, PICTURE::Cell at, const Choice &choice) {
  tell({});
  if (PICTURE::seat(DOCUMENTS::GET::picture(document).size, at) == NONE) return;
  asked().insert_or_assign(
    document, Asked{
                .at = at,
                .choice = choice,
                .colour = SESSION::COLOURS::GET::first(),
                .work = nullptr,
                .since = DISK::GET::clock()});
}

auto PIXELS::VIEWS::FILL::withdraw() -> Flag {
  const Whole document = DOCUMENTS::GET::front();
  const auto found = asked().extract(document);
  if (found.empty()) return false;
  if (found.mapped().work) static_cast<void>(WORK::ACTS::halt(document));
  return true;
}

void PIXELS::VIEWS::FILL::tell(const Told &told) { ::last = told; }

auto PIXELS::VIEWS::FILL::GET::choice() -> const Choice & { return ::chosen; }

auto PIXELS::VIEWS::FILL::GET::working(Whole document) -> Flag {
  return asked().contains(document);
}

auto PIXELS::VIEWS::FILL::GET::told() -> const Told & { return ::last; }
