// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.recolour.hpp"

namespace {

PIXELS::VIEWS::RECOLOUR::Told told;

}  // namespace

void PIXELS::VIEWS::RECOLOUR::tell(const Told &told) { ::told = told; }

auto PIXELS::VIEWS::RECOLOUR::GET::told() -> const Told & { return ::told; }
