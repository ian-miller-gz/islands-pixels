// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
using LAYERS::Act;

struct Owed {
  Whole document = 0;
  Act act;
};
Vector<Owed> owed;

void soon(Whole document, const Act &act) {
  if (::owed.empty() && DOCUMENTS::ready(document)) return act();
  ::owed.push_back({document, act});
}

}  // namespace

void PIXELS::VIEWS::LAYERS::settle() {
  while (!::owed.empty()) {
    const Owed first = ::owed.front();
    const Flag stands = DOCUMENTS::GET::stands(first.document);
    if (stands && !DOCUMENTS::ready(first.document)) return;
    ::owed.erase(::owed.begin());
    if (stands) first.act();
  }
}

auto PIXELS::VIEWS::LAYERS::waits() -> Flag { return !::owed.empty(); }

auto PIXELS::VIEWS::LAYERS::act(Whole document, const Act &act) -> Flag {
  if (!DOCUMENTS::GET::stands(document)) return false;
  if (!PIECE::GET::idle(document)) return false;
  ::soon(document, act);
  return true;
}

auto PIXELS::VIEWS::LAYERS::edit(Whole document, const Maker &maker) -> Flag {
  return act(document, [document, maker] {
    static_cast<void>(
      DOCUMENTS::apply(document, maker(DOCUMENTS::GET::picture(document))));
  });
}

auto PIXELS::VIEWS::LAYERS::change(
  Whole document, Whole layer,
  const std::function<void(PICTURE::Facts &facts)> &change) -> Flag {
  return edit(document, [layer, change](const PICTURE::Picture &picture) {
    PICTURE::Facts facts = PICTURE::layer(picture, layer).facts;
    change(facts);
    return PICTURE::STACK::changed(picture, {{layer, std::move(facts)}});
  });
}

void PIXELS::VIEWS::LAYERS::aim(Whole document, Whole layer) {
  if (!DOCUMENTS::GET::stands(document)) return;
  if (DOCUMENTS::GET::picture(document).aimed == layer) return;
  ::soon(document, [document, layer] { DOCUMENTS::aim(document, layer); });
}
