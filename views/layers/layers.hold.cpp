// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::STACK::Change;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace HOLD = LAYERS::HOLD;

struct Held {
  Whole document = 0;
  Vector<Change> changes;
  Flag landing = false;
};
Held held;

void closed(Whole document) {
  if (document == ::held.document) static_cast<void>(HOLD::drop());
}

const Flag filed = DOCUMENTS::offer({.name = LAYERS::NAME, .closed = ::closed});

}  // namespace

auto PIXELS::VIEWS::LAYERS::HOLD::take(Whole document) -> Flag {
  if (stands() || !DOCUMENTS::GET::stands(document)) return false;
  if (!PIECE::GET::idle(document)) return false;
  ::held = {.document = document};
  return true;
}

void PIXELS::VIEWS::LAYERS::HOLD::show(const Vector<Change> &changes) {
  ::held.changes = changes;
}

void PIXELS::VIEWS::LAYERS::HOLD::land() { ::held.landing = stands(); }

auto PIXELS::VIEWS::LAYERS::HOLD::drop() -> Flag {
  const Held last = std::exchange(::held, {});
  SURFACE::back(last.document, NAME);
  return last.document != 0;
}

void PIXELS::VIEWS::LAYERS::HOLD::lay() {
  if (!stands() || !DOCUMENTS::ready(::held.document)) return;
  const auto &[document, changes, landing] = ::held;
  PICTURE::Edit edit =
    PICTURE::STACK::changed(DOCUMENTS::GET::picture(document), changes);
  if (!landing) return void(SURFACE::show(document, NAME, edit.after, LIVE));
  static_cast<void>(DOCUMENTS::apply(document, std::move(edit)));
  static_cast<void>(drop());
}

auto PIXELS::VIEWS::LAYERS::HOLD::stands() -> Flag {
  return ::held.document != 0;
}
