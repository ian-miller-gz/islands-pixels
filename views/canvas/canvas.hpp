// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/backend/passes.hpp>

namespace PIXELS::VIEWS::CANVAS {

void zooming(Flag plain);

void lay(Whole region, GFX::Pass &pass);

void wheel(Whole region);

auto carried() -> Flag;

auto ready() -> Flag;

namespace GET {

auto zooming() -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::CANVAS
