// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>

#include "viewport.written.hpp"

namespace {
constexpr Char BETWEEN = ' ';
}

auto PIXELS::VIEWPORT::written(Point at) -> String {
  return std::format("{:.3f}{}{:.3f}", at.x, ::BETWEEN, at.y);
}

auto PIXELS::VIEWPORT::read(const String &text) -> std::optional<Point> {
  const Vector<String> parts = STRING::split(text, ::BETWEEN);
  if (parts.size() != 2) return std::nullopt;
  const Point at{
    STRING::number<Float>(parts[0], NAN), STRING::number<Float>(parts[1], NAN)};
  if (!std::isfinite(at.x) || !std::isfinite(at.y)) return std::nullopt;
  return at;
}
