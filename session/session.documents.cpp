// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <random>
#include <utility>

#include "../palette.hpp"
#include "../work.hpp"
#include "session.documents.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::DOCUMENTS;

constexpr Whole HALF = 32;

struct Standing {
  Vector<Document> documents;
  Whole front = 0, last = 0;
};
Standing standing;

auto bare(const PICTURE::Picture &picture, const HISTORY::History &history)
  -> Flag {
  return history.entries.empty() && picture.palette == PALETTE::Palette{};
}

}  // namespace

auto PIXELS::SESSION::DOCUMENTS::held(Whole document) -> Document * {
  const auto found =
    std::ranges::find(::standing.documents, document, &Document::document);
  return found == ::standing.documents.end() ? nullptr : &*found;
}

auto PIXELS::SESSION::DOCUMENTS::drawn() -> Whole {
  std::random_device device;
  Whole number = 0;
  while (number == 0) number = Whole(device()) << ::HALF | device();
  return number;
}

auto PIXELS::SESSION::DOCUMENTS::open(
  PICTURE::Picture picture, const Origin &origin, HISTORY::History history)
  -> Whole {
  const Whole document = ++::standing.last;
  if (::bare(picture, history)) picture.palette = PALETTE::ramps();
  ::standing.documents.push_back(
    {document, origin, std::move(picture), std::move(history)});
  Whole &number = ::standing.documents.back().origin.number;
  if (number == 0) number = drawn();
  tell(hearers(), &Hearer::opened, document);
  front(document);
  return document;
}

void PIXELS::SESSION::DOCUMENTS::close(Whole document) {
  if (!GET::stands(document)) return;
  static_cast<void>(WORK::ACTS::halt(document));
  tell(hearers(), &Hearer::closed, document);
  std::erase_if(::standing.documents, [document](const Document &one) {
    return one.document == document;
  });
  if (::standing.front != document) return;
  ::standing.front = 0;
  if (!::standing.documents.empty())
    front(::standing.documents.back().document);
}

void PIXELS::SESSION::DOCUMENTS::rename(Whole document, const Origin &origin) {
  Document *named = held(document);
  if (named == nullptr) return;
  const Whole number = named->origin.number;
  named->origin = origin;
  if (origin.number == 0) named->origin.number = number;
}

void PIXELS::SESSION::DOCUMENTS::front(Whole document) {
  if (::standing.front == document || !GET::stands(document)) return;
  ::standing.front = document;
  tell(hearers(), &Hearer::fronted, document);
}

auto PIXELS::SESSION::DOCUMENTS::GET::all() -> Vector<Whole> {
  Vector<Whole> all;
  for (const Document &one : ::standing.documents) all.push_back(one.document);
  return all;
}

auto PIXELS::SESSION::DOCUMENTS::GET::front() -> Whole {
  return ::standing.front;
}
