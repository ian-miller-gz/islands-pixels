// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::VIEWS::PREVIEW {

void head(Whole region);

void move(Whole region);

void pull(Whole region);

void release(Whole region);

void seat(Whole region);

void renew(Whole region);

void window(Whole region);

auto pulled(Whole region) -> Flag;

auto carried() -> Flag;

}  // namespace PIXELS::VIEWS::PREVIEW
