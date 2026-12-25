// SPDX-License-Identifier: AGPL-3.0-or-later
#include "split.arranged.hpp"

#include "split.internal.hpp"

void PIXELS::VIEWS::SPLIT::arrange(const Arrangement &wanted) {
  for (Whole region = 0; region < REGIONS; ++region)
    if (const View *one = view(wanted.views[region])) name(region, one->name);
  begin({.open = wanted.open, .share = wanted.share});
}

auto PIXELS::VIEWS::SPLIT::filed(const String &name) -> Flag {
  return view(name.c_str()) != nullptr;
}

auto PIXELS::VIEWS::SPLIT::GET::arrangement() -> Arrangement {
  return {
    .open = state().open,
    .share = state().share,
    .views = {named(UPPER), named(LOWER)}};
}
