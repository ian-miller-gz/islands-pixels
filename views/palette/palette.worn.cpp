// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../../disk.hpp"
#include "../../text.hpp"
#include "palette.fewer.hpp"
#include "palette.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace WORN = TOOLS::WORN;
namespace FEWER = VIEWS::PALETTE::FEWER;

constexpr STRING::Hot READING = "note.reading", UNDRAWN = "note.undrawn";
constexpr Whole SHARE = 64;

struct Reading {
  WORN::Work work;
  FEWER::Work fewer;
  Whole from = 0;
  Float since = 0.0f;
};
Whole owed = 0;
std::weak_ptr<Reading> standing;
VIEWS::PALETTE::Worn last;

auto turned(Reading &reading) -> Flag {
  return WORN::over(reading.work)
           ? FEWER::turn(reading.fewer, ::SHARE)
           : WORN::turn(reading.work, ::SHARE) && !WORN::over(reading.work);
}

void landed(Whole document, const Reading &reading) {
  const auto &[work, fewer, from, since] = reading;
  ::last = {
    .frames = TEXTURE::GET::frame() - from,
    .seconds = DISK::GET::clock() - since};
  const auto swatches =
    WORN::over(work) ? FEWER::done(fewer) : WORN::done(work);
  if (swatches.empty()) return FOOT::note(FOOT::TOLD, ::UNDRAWN);
  static_cast<void>(VIEWS::PALETTE::take(
    document, {PIXELS::TEXT::get(VIEWS::PALETTE::GIVEN), swatches}));
}

void begun(Whole document) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const auto reading = std::make_shared<Reading>(
    WORN::begin(picture), FEWER::begin(picture), TEXTURE::GET::frame(),
    DISK::GET::clock());
  ::standing = reading;
  static_cast<void>(MAKING::begin(
    document, {.note = ::READING,
               .turn = [reading] { return ::turned(*reading); },
               .land = [reading, document] { ::landed(document, *reading); }}));
}

}  // namespace

void PIXELS::VIEWS::PALETTE::wear(Whole document) {
  if (PIECE::GET::idle(document)) ::owed = document;
}

void PIXELS::VIEWS::PALETTE::wearing() {
  if (!DOCUMENTS::GET::stands(::owed)) ::owed = 0;
  if (::owed == 0 || !DOCUMENTS::ready(::owed)) return;
  ::begun(std::exchange(::owed, 0));
}

auto PIXELS::VIEWS::PALETTE::GET::worn() -> const Worn & {
  ::last.stands = ::owed != 0 || !::standing.expired();
  return ::last;
}
