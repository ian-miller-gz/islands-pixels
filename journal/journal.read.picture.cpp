// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "journal.limits.hpp"
#include "journal.read.records.hpp"
#include "journal.taken.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::JOURNAL;
using BYTES::Body;
using PICTURE::Picture;

constexpr Whole MOST = PICTURE::MOST;

auto palette(Body &body, const String &machine) -> PALETTE::Palette {
  PALETTE::Palette palette{PARTS::name(body), {}, machine};
  for (Whole left = BYTES::whole(body, 0, PALETTE::MOST); left > 0 && body.good;
       --left) {
    PALETTE::Swatch swatch;
    for (PALETTE::Channel *channel : {&swatch.red, &swatch.green, &swatch.blue})
      if (const Byte *at = BYTES::raw(body, sizeof(*channel)))
        *channel = PALETTE::Channel(*at);
    swatch.name = PARTS::name(body);
    palette.swatches.push_back(std::move(swatch));
  }
  return palette;
}

}  // namespace

auto PIXELS::JOURNAL::PARTS::taken(Taking &taking, const Picture &before)
  -> Picture {
  Body &body = taking.body;
  Picture after = before;
  const Whole parts = BYTES::whole(body, 0, ALL);
  after.aimed = BYTES::whole(body, 0, LIMIT::NUMBER);
  if ((parts & SIZE) != 0) after.size = size(body);
  if ((parts & CELL) != 0)
    for (Whole *side :
         {&after.cell.w, &after.cell.h, &after.cell.x, &after.cell.y})
      *side = BYTES::whole(body, 0, ::MOST);
  if ((parts & NEXT) != 0) after.next = BYTES::whole(body, 1, LIMIT::NUMBER);
  if ((parts & STACK) != 0) layers(taking, before, after);
  if ((parts & SELECTION) != 0) after.selection = mask(taking);
  if ((parts & PIECE) != 0) after.piece = piece(taking);
  if ((parts & PALETTE) != 0)
    after.palette = ::palette(body, before.palette.machine);
  if ((parts & MACHINE) != 0) after.palette.machine = name(body);
  if (agreed(after))
    aim(after, after.aimed);
  else
    BYTES::refuse(body);
  return after;
}

void PIXELS::JOURNAL::PARTS::aim(Picture &picture, Whole layer) {
  const Flag stands = PICTURE::place(picture, layer) != NONE;
  picture.aimed = stands ? layer : picture.layers.back().number;
}

auto PIXELS::JOURNAL::RECORD::pictured(Reading &reading, Body &body) -> Flag {
  static_cast<void>(BYTES::integer(body, LIMIT::TIME));
  const Whole standing = BYTES::whole(body, 0, LIMIT::NUMBER - 1);
  PARTS::Taking taking{reading, body, {}};
  Picture picture = PARTS::taken(taking, {});
  if (!BYTES::spent(body)) return false;
  reading.fresh.clear();
  reading.held = 0;
  reading.read.picture = std::move(picture);
  HISTORY::History &history = reading.read.history;
  history = {{}, 0, standing, standing + 1, history.count};
  return true;
}

auto PIXELS::JOURNAL::RECORD::named(Reading &reading, Body &body) -> Flag {
  reading.read.head = head(body);
  return BYTES::spent(body);
}
