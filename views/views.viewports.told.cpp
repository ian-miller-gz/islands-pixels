// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.viewports.internal.hpp"

void PIXELS::VIEWS::VIEWPORTS::stand(
  Whole region, Whole document, const VIEWPORT::Stand &stand) {
  if (document != 0 && region < SPLIT::REGIONS)
    stands()[document][region] = stand;
}

auto PIXELS::VIEWS::VIEWPORTS::GET::told(Whole region, Whole document)
  -> VIEWPORT::Stand {
  const auto at = stands().find(document);
  const Flag none = at == stands().end() || region >= SPLIT::REGIONS;
  if (none || at->second[region].fitted) return {};
  return at->second[region];
}
