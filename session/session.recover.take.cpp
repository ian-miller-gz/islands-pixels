// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <utility>

#include "../work.hpp"
#include "session.file.holder.hpp"
#include "session.file.internal.hpp"
#include "session.recover.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using namespace PIXELS::SESSION::RECOVER;

struct Answered {
  Whole left = 0, front = 0;
  Flag whole = true;
  Then then;
};

struct Taking {
  Loading loading;
  String path;
};

auto idle(Whole document) -> Flag {
  return DOCUMENTS::GET::document(document).history.count == 0 &&
         !FILING::GET::unsaved(document) && !FILING::GET::saving(document);
}

auto stood(Taking &taking) -> Whole {
  auto &[entry, reading, loaded] = taking.loading;
  if (!loaded) return 0;
  JOURNAL::Read &read = *loaded;
  const Whole holder = taking.path.empty() ? 0 : FILING::holder(taking.path);
  const Flag own = !taking.path.empty() && (holder == 0 || ::idle(holder));
  read.head.worked = read.head.worked || (!own && !entry.path.empty());
  const Whole number =
    own && holder != 0 ? entry.number : FILING::lasting(entry.number);
  const Whole document = GUARD::take(
    entry.file, std::move(read),
    {own ? entry.name : called(entry.name, {}), own ? taking.path : "",
     number});
  if (document == 0 || !own || holder == 0) return document;
  GUARD::close(holder, JOURNAL::SAVED);
  DOCUMENTS::close(holder);
  return document;
}

void landed(Taking &taking, Answered &answered) {
  const Whole document = ::stood(taking);
  FILING::end(FILING::OPENED);
  std::erase(standing().taken, taking.loading.entry.file);
  answered.whole = answered.whole && document != 0;
  if (answered.front == 0) answered.front = document;
  if (--answered.left > 0) return;
  DOCUMENTS::front(answered.front);
  look();
  if (answered.then) answered.then(answered.whole);
}

auto turned(Taking &taking) -> Flag {
  if (!RECOVER::turn(taking.loading)) return false;
  if (borne(taking.path) != taking.loading.entry.number) taking.path.clear();
  return true;
}

}  // namespace

void PIXELS::SESSION::RECOVER::take(const String &path, Then then) {
  Vector<Entry> chosen;
  for (const Whole entry : GET::offered(path))
    chosen.push_back(standing().entries[entry]);
  const Vector<String> paths = named(chosen);
  const auto answered = std::make_shared<::Answered>(
    ::Answered{.left = chosen.size(), .then = std::move(then)});
  for (Whole one = 0; one < chosen.size(); ++one) {
    const auto taking =
      std::make_shared<::Taking>(::Taking{{.entry = chosen[one]}, paths[one]});
    standing().taken.push_back(chosen[one].file);
    std::erase_if(standing().entries, [&](const Entry &entry) {
      return entry.file == chosen[one].file;
    });
    FILING::begin(FILING::OPENED);
    WORK::SAVES::ask(
      {.turn = [taking] { return ::turned(*taking); },
       .land = [taking, answered] { ::landed(*taking, *answered); },
       .drop = nullptr});
  }
}
