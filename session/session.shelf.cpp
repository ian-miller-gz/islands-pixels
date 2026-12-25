// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.shelf.hpp"

#include <algorithm>
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "../work.hpp"
#include "session.places.hpp"
#include "session.shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using SHELF::Kept;

constexpr STRING::Hot FOLDER = "/palettes";

struct Shown {
  Vector<SHELF::Entry> entries;
  Whole turns = 0, waiting = 0;
  Float seconds = 0.0f;
};
Shown shown;

struct Act {
  SHELF::Told told;
  Vector<SHELF::Entry> entries;
  Float since = DISK::GET::clock();
};

auto folder() -> String {
  const String data = PLACES::GET::data();
  return data.empty() ? data : data + ::FOLDER;
}

auto kept() -> Kept & {
  static Kept kept = {.folder = ::folder()};
  return kept;
}

void landed(Act &act, const SHELF::Then &then) {
  std::swap(::shown.entries, act.entries);
  ::shown.seconds = DISK::GET::clock() - act.since;
  ++::shown.turns;
  --::shown.waiting;
  if (then) then(act.told);
}

}  // namespace

void PIXELS::SESSION::SHELF::ask(
  std::function<Told(Kept &)> act, Then then, Flag anew) {
  const auto asked = std::make_shared<Act>();
  ++::shown.waiting;
  WORK::SAVES::ask(
    {.turn =
       [asked, act = std::move(act), anew] {
         if (anew || !::kept().read) read(::kept());
         asked->told = act(::kept());
         asked->entries = ::kept().entries;
         return true;
       },
     .land = [asked, then = std::move(then)] { ::landed(*asked, then); },
     .drop = {}});
}

auto PIXELS::SESSION::SHELF::GET::entries() -> const Vector<Entry> & {
  return ::shown.entries;
}

auto PIXELS::SESSION::SHELF::GET::ready() -> Flag { return ::shown.turns > 0; }

auto PIXELS::SESSION::SHELF::GET::kept() -> Flag { return !::folder().empty(); }

auto PIXELS::SESSION::SHELF::GET::turns() -> Whole { return ::shown.turns; }

auto PIXELS::SESSION::SHELF::GET::waiting() -> Whole { return ::shown.waiting; }

auto PIXELS::SESSION::SHELF::GET::seconds() -> Float { return ::shown.seconds; }
