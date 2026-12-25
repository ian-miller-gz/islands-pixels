// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "journal.parts.hpp"
#include "journal.tile.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::JOURNAL;

void written(Pen &pen, Bytes &out) {
  const Owed &owed = pen.owed[pen.next++];
  Bytes body;
  BYTES::whole(body, owed.number);
  JOURNAL::tile(body, *owed.tile);
  RECORD::add(out, RECORD::TILE, body);
}

void turned(Pen &pen, Bytes &out) {
  BYTES::raw(out, pen.record.data(), pen.record.size());
  pen.record.clear();
  pen.owed.clear();
  pen.next = 0;
  if (pen.acts.empty()) return;
  std::erase_if(
    pen.known, [](const auto &one) { return one.second.tile.expired(); });
  const auto act = std::move(pen.acts.front());
  pen.acts.pop_front();
  std::visit([&pen](const auto &one) { PARTS::made(pen, one); }, act);
}

auto begun(
  Flag journal, const Head &head, const PICTURE::Picture &picture,
  Whole standing) -> Pen {
  Pen pen;
  Bytes body;
  RECORD::open(pen.record, journal);
  RECORD::head(body, head);
  RECORD::add(pen.record, RECORD::HEAD, body);
  add(pen, Walk{head.began, standing, picture});
  return pen;
}

}  // namespace

auto PIXELS::JOURNAL::begin(
  const Head &head, const PICTURE::Picture &picture, Whole standing) -> Pen {
  return ::begun(true, head, picture, standing);
}

auto PIXELS::JOURNAL::whole(
  const PICTURE::Picture &picture, const Head &head, Whole standing) -> Pen {
  return ::begun(false, head, picture, standing);
}

void PIXELS::JOURNAL::add(Pen &pen, Step step) {
  pen.acts.emplace_back(std::move(step));
}

void PIXELS::JOURNAL::add(Pen &pen, Walk walk) {
  pen.acts.emplace_back(std::move(walk));
}

auto PIXELS::JOURNAL::turn(Pen &pen, Bytes &out, Whole tiles) -> Flag {
  while (!pen.record.empty() || !pen.acts.empty()) {
    for (; pen.next < pen.owed.size(); --tiles) {
      if (tiles == 0) return false;
      ::written(pen, out);
    }
    ::turned(pen, out);
  }
  return true;
}
