// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.convert.hpp"

#include <utility>

#include "session.convert.internal.hpp"
#include "session.documents.hpp"
#include "session.file.hpp"

namespace {
using namespace PIXELS;
using SESSION::CONVERT::Making;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace NAMES = PALETTE::NAMES;

constexpr STRING::Hot NOTE = "note.converting";
constexpr Whole NOWHERE = 0;

void landed(Making &making) {
  static_cast<void>(DOCUMENTS::open(
    std::move(making.made),
    {.name = SESSION::CONVERT::named(making.name), .worked = true}));
}

}  // namespace

auto PIXELS::SESSION::CONVERT::named(const String &name, Flag fresh) -> String {
  Vector<String> names;
  if (!fresh) names.push_back(name);
  for (const Whole document : DOCUMENTS::GET::all())
    names.push_back(FILING::GET::name(document));
  return NAMES::free(names, name);
}

auto PIXELS::SESSION::CONVERT::called(Whole document, const String &unnamed)
  -> String {
  const String name =
    NAMES::typed(DOCUMENTS::GET::document(document).origin.name);
  return name.empty() ? unnamed : name;
}

auto PIXELS::SESSION::CONVERT::ask(
  Whole document, const String &unnamed, Step step) -> Answer {
  if (!DOCUMENTS::GET::stands(document)) return ABSENT;
  const auto &[number, origin, picture, history] =
    DOCUMENTS::GET::document(document);
  const auto making = std::make_shared<Making>();
  making->picture = picture;
  making->name = called(document, unnamed);
  making->step = std::move(step);
  const Flag taken = WORK::ACTS::ask(
    {::NOWHERE,
     ::NOTE,
     {.turn = [making] { return turn(*making); },
      .land = [making] { ::landed(*making); },
      .drop = nullptr}});
  return taken ? TAKEN : BUSY;
}

auto PIXELS::SESSION::CONVERT::halt() -> Flag {
  return WORK::ACTS::halt(::NOWHERE);
}

auto PIXELS::SESSION::CONVERT::GET::working() -> Flag {
  return WORK::ACTS::GET::busy(::NOWHERE);
}
