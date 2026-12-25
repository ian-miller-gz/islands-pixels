// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../text.hpp"
#include "layers.internal.hpp"

namespace {
constexpr STRING::Hot ABLE = "paper", IDLE = "paper.idle";
}  // namespace

void PIXELS::VIEWS::LAYERS::head(
  GUI::Handle page, Whole document, const PICTURE::Picture &picture) {
  const PICTURE::Facts &facts = faded(picture).facts;
  const Integer percent = Integer(PICTURE::STACK::percent(facts.opacity));
  NUMBER::write(page, {OPACITY, percent, 0, Integer(PICTURE::STACK::FULL)});
  CELLS::dim(page, OPACITY, document == 0);
  for (const STRING::Hot id : {BLEND, ADD})
    GUI::set(page, id, GUI::Style{document == 0 ? ::IDLE : ::ABLE});
  const String blend = std::format("blend.{}", Whole(facts.blend));
  GUI::set(page, BLEND, GUI::Text{PIXELS::TEXT::get(blend)});
}
