// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::VIEWS::REGIONS {

void set(Whole region, Whole document);

void follow(Whole region, Flag on);

void named(auto (*name)(Whole document)->String);

void crossed(void (*cross)(Whole document));

namespace GET {

auto document(Whole region) -> Whole;

}  // namespace GET

}  // namespace PIXELS::VIEWS::REGIONS
