// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "session.convert.internal.hpp"
#include "session.documents.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION::CONVERT;

void opened(PICTURE::Picture picture) {
  Bench &one = bench();
  static_cast<void>(PIXELS::SESSION::DOCUMENTS::open(
    std::move(picture),
    {.name = named(one.image.name, one.image.read), .worked = true}));
  one.creating = false;
  one.created = true;
  let();
}

}  // namespace

void PIXELS::SESSION::CONVERT::let() {
  Bench &one = bench();
  one.image = {};
  if (one.reading != READING) one.reading = NOTHING;
  one.wanted.reset();
  one.result.reset();
  one.kept = {};
}

void PIXELS::SESSION::CONVERT::created() {
  Bench &one = bench();
  PALETTE::Palette palette = one.result->palette;
  if (palette.name.empty()) palette.name = one.given;
  const auto picture = std::make_shared<PICTURE::Picture>();
  hand(
    CREATES, {.turn =
                [picture, palette, result = one.result] {
                  *picture =
                    PIXELS::CONVERT::picture(result->made.full, palette);
                  return true;
                },
              .land = [picture] { ::opened(std::move(*picture)); },
              .drop = nullptr});
}
