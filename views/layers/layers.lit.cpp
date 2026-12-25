// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.lit.hpp"
#include "layers.order.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr Float LONG = 0.7f;

LAYERS::Lit now;

void refused(Whole document, const PICTURE::Bar &bar) {
  LAYERS::light(document, bar.layer, !bar.hidden);
}

auto gone() -> Flag {
  const PICTURE::Picture &picture =
    SESSION::DOCUMENTS::GET::picture(::now.document);
  return PICTURE::place(picture, ::now.layer) == NONE;
}

const Flag filed =
  SESSION::DOCUMENTS::offer({.name = "layers.lit", .refused = ::refused});

}  // namespace

void PIXELS::VIEWS::LAYERS::light(Whole document, Whole layer, Flag lock) {
  ::now = {document, layer, lock, ::LONG};
  reveal(document, layer);
}

auto PIXELS::VIEWS::LAYERS::lit() -> const Lit & { return ::now; }

void PIXELS::VIEWS::LAYERS::dimmed() {
  if (::gone()) ::now.left = 0.0f;
  const Flag lights = ::now.left > 0.0f;
  tell(
    {.taker = GET::taker(),
     .first = GUI::GET::first(GET::page(), LIST),
     .lit = lights ? ::now.layer : 0,
     .lock = ::now.lock,
     .carried = carried().layer});
  ::now.left = std::max(::now.left - VIEWS::GET::seconds(), 0.0f);
}
