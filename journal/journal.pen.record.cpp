// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.parts.hpp"

using namespace PIXELS::JOURNAL;

void PIXELS::JOURNAL::PARTS::made(Pen &pen, const Step &step) {
  const auto &[edit, number, bytes] = step.entry;
  Bytes body;
  BYTES::integer(body, step.time);
  BYTES::whole(body, number);
  BYTES::whole(body, step.base);
  BYTES::whole(body, edit.kind);
  if (edit.kind == PIXELS::PICTURE::FRAMED) {
    BYTES::integer(body, edit.corner.x);
    BYTES::integer(body, edit.corner.y);
  }
  BYTES::whole(body, edit.before.aimed);
  PARTS::Making making{pen, body, PARTS::known(edit.before)};
  PARTS::add(making, edit.before, edit.after);
  RECORD::add(pen.record, RECORD::EDIT, body);
  JOURNAL::step(pen.track, number, step.base);
}

void PIXELS::JOURNAL::PARTS::made(Pen &pen, const Walk &walk) {
  const Flag held = JOURNAL::walk(pen.track, walk.standing);
  Bytes body;
  BYTES::integer(body, walk.time);
  BYTES::whole(body, walk.standing);
  if (held) {
    BYTES::whole(body, walk.picture.aimed);
    return RECORD::add(pen.record, RECORD::WALK, body);
  }
  PARTS::Making making{pen, body, {}};
  PARTS::add(making, {}, walk.picture);
  RECORD::add(pen.record, RECORD::PICTURE, body);
  JOURNAL::begin(pen.track, walk.standing);
}
