// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "viewport.hpp"

namespace PIXELS::VIEWPORT {

auto written(Point at) -> String;

auto read(const String &text) -> std::optional<Point>;

}  // namespace PIXELS::VIEWPORT
