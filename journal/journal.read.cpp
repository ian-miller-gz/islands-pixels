// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "journal.limits.hpp"
#include "journal.read.records.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::JOURNAL;

void ended(Reading &reading, Health health) {
  reading.ended = true;
  reading.fresh.clear();
  reading.read.health = reading.read.picture.layers.empty() ? DAMAGED : health;
}

auto placed(const Reading &reading, Whole kind) -> Flag {
  const Flag first = reading.at == RECORD::FIRST;
  if (kind == 0 || kind >= RECORD::KINDS) return false;
  if ((kind == RECORD::HEAD) != first) return false;
  const Flag stands = !reading.read.picture.layers.empty();
  if (kind == RECORD::EDIT || kind == RECORD::WALK)
    return reading.journal && stands;
  return reading.journal || !stands;
}

void taken(Reading &reading) {
  if (reading.at == reading.bytes.size()) return ::ended(reading, WHOLE);
  if (reading.held > LIMIT::ROOM) return ::ended(reading, DAMAGED);
  RECORD::Record record;
  if (!RECORD::next(reading.bytes, reading.at, record))
    return ::ended(reading, TORN);
  if (
    !::placed(reading, record.kind) ||
    !RECORD::READERS[record.kind](reading, record.body))
    return ::ended(reading, DAMAGED);
  reading.at = reading.read.good = record.end;
}

auto penned(const Reading &reading) -> Pen {
  Pen pen;
  pen.count = reading.tiles.size();
  for (Whole place = 0; place < reading.tiles.size(); ++place)
    if (const PICTURE::Tile tile = reading.tiles[place].tile.lock())
      pen.known[tile.get()] = {tile, place + 1};
  const HISTORY::History &history = reading.read.history;
  pen.track = {true, {}, history.done, history.base};
  for (const HISTORY::Entry &entry : history.entries)
    pen.track.numbers.push_back(entry.number);
  return pen;
}

}  // namespace

auto PIXELS::JOURNAL::open(Bytes bytes) -> Reading {
  Reading reading;
  reading.bytes = std::move(bytes);
  reading.read.bytes = reading.bytes.size();
  if (const Health health = RECORD::opened(reading.bytes, reading.journal)) {
    reading.ended = true;
    reading.read.health = health;
    return reading;
  }
  reading.at = reading.read.good = RECORD::FIRST;
  return reading;
}

auto PIXELS::JOURNAL::turn(Reading &reading, Whole records) -> Flag {
  for (; records > 0 && !reading.ended; --records) ::taken(reading);
  return reading.ended;
}

auto PIXELS::JOURNAL::done(Reading &reading) -> Read {
  auto &[health, head, picture, history, good, bytes, pen] = reading.read;
  history.next = std::max(history.next, head.standing + 1);
  if (reading.journal) pen = ::penned(reading);
  return std::move(reading.read);
}
