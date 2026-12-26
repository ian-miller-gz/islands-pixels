// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../palette.hpp"
#include "../work.hpp"
#include "session.file.internal.hpp"
#include "session.recover.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::RECOVER;

auto stood(Loading &loading) -> Flag {
  if (!loading.read) return false;
  JOURNAL::Read &read = *loading.read;
  return DOCUMENTS::open(
           std::move(read.picture),
           {.name = called(loading.entry.name, {loading.entry.name}),
            .worked = true},
           std::move(read.history)) != 0;
}

}  // namespace

auto PIXELS::SESSION::RECOVER::called(const String &name, Vector<String> names)
  -> String {
  for (const Whole document : DOCUMENTS::GET::all())
    names.push_back(FILING::GET::name(document));
  return name.empty() ? name : PALETTE::NAMES::free(names, name);
}

auto PIXELS::SESSION::RECOVER::open(Whole entry, Then then) -> Flag {
  const Vector<Entry> &entries = standing().entries;
  if (entry >= entries.size()) return false;
  if (entries[entry].health == JOURNAL::NEWER) return false;
  const auto loading = std::make_shared<Loading>(Loading{entries[entry]});
  FILING::begin(FILING::OPENED);
  WORK::SAVES::ask(
    {.turn = [loading] { return RECOVER::turn(*loading); },
     .land =
       [loading, then = std::move(then)] {
         const Flag whole = ::stood(*loading);
         FILING::end(FILING::OPENED);
         if (then) then(whole);
       },
     .drop = nullptr});
  return true;
}
