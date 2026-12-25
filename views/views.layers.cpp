// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.layers.hpp"

namespace {

PIXELS::VIEWS::LAYERS::Told standing;

}  // namespace

void PIXELS::VIEWS::LAYERS::tell(const Told &told) { ::standing = told; }

auto PIXELS::VIEWS::LAYERS::GET::told() -> const Told & { return ::standing; }
