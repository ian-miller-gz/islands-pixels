// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../palette.hpp"
#include "session.file.internal.hpp"
#include "session.guard.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::FILE;

auto titled() -> String {
  if (standing().unnamed.empty()) return {};
  Vector<String> names;
  for (const Whole document : DOCUMENTS::GET::all())
    names.push_back(FILE::GET::name(document));
  return PALETTE::NAMES::free(names, standing().unnamed);
}

void opened(Whole document) {
  const Flag bare = DOCUMENTS::GET::document(document).origin.name.empty();
  standing().documents.push_back({document, bare ? ::titled() : "", ""});
}

void closed(Whole document) {
  std::erase_if(standing().documents, [document](const Known &one) {
    return one.document == document;
  });
  std::erase_if(standing().waiting, [document](const Asked &one) {
    return one.document == document;
  });
}

const Flag filed =
  DOCUMENTS::offer({.name = "file", .opened = ::opened, .closed = ::closed});

}  // namespace

auto PIXELS::SESSION::FILE::standing() -> Standing & {
  static Standing standing;
  return standing;
}

auto PIXELS::SESSION::FILE::known(Whole document) -> Known * {
  Vector<Known> &all = standing().documents;
  const auto found = std::ranges::find(all, document, &Known::document);
  return found == all.end() ? nullptr : &*found;
}

void PIXELS::SESSION::FILE::begin(Kind kind) { ++standing().working[kind]; }

void PIXELS::SESSION::FILE::land(const Landed &landed) {
  end(landed.kind);
  standing().coming.push_back(landed);
}

void PIXELS::SESSION::FILE::end(Kind kind) { --standing().working[kind]; }

void PIXELS::SESSION::FILE::turn() {
  standing().landed = std::exchange(standing().coming, {});
}

void PIXELS::SESSION::FILE::unnamed(const String &name) {
  standing().unnamed = name;
  for (Known &one : standing().documents)
    if (GET::name(one.document).empty()) one.title = ::titled();
}

auto PIXELS::SESSION::FILE::GET::landed() -> const Vector<Landed> & {
  return standing().landed;
}

auto PIXELS::SESSION::FILE::GET::working(Kind kind) -> Whole {
  return standing().working[kind];
}

auto PIXELS::SESSION::FILE::GET::saving(Whole document) -> Flag {
  return std::ranges::contains(standing().saving, document);
}

auto PIXELS::SESSION::FILE::GET::unsaved(Whole document) -> Flag {
  if (!DOCUMENTS::GET::stands(document)) return false;
  const GUARD::Own own = GUARD::GET::own(document);
  const auto &history = DOCUMENTS::GET::document(document).history;
  return own.worked || HISTORY::standing(history) != own.standing;
}
