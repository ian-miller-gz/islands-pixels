// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.outline.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <format>

#include "views.room.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;
using ROOM::Box;

constexpr Float RINGS[] = {1.0f, 0.0f};
constexpr Whole SIDES = 4;

auto numbered(const String &id, Whole number) -> String {
  return std::format("{}.{}", id, number);
}

auto rounded(const VIEWPORT::Window &part, Float scale) -> Box {
  const Float x = std::round(part.from.x * scale);
  const Float y = std::round(part.from.y * scale);
  return {
    x, y, std::round(part.to.x * scale) - x, std::round(part.to.y * scale) - y};
}

auto sides(const Box &box) -> std::array<Box, SIDES> {
  const auto &[x, y, w, h] = box;
  return {
    {{x, y, w, 1.0f},
     {x, y + h - 1.0f, w, 1.0f},
     {x, y, 1.0f, h},
     {x + w - 1.0f, y, 1.0f, h}}};
}

void seated(GUI::Handle page, const String &id, const Box &box, Float scale) {
  const Flag stands = box.w > 0.0f && box.h > 0.0f;
  GUI::set(page, id.c_str(), GUI::Visibility{stands});
  if (!stands) return;
  GUI::set(page, id.c_str(), GUI::Position{box.x / scale, box.y / scale});
  GUI::set(page, id.c_str(), GUI::Extent{box.w / scale, box.h / scale});
}

}  // namespace

void PIXELS::VIEWS::OUTLINE::seat(
  GUI::Handle page, const String &id, const VIEWPORT::Window &part,
  Float scale) {
  ::seated(page, id, ::rounded(part, scale), scale);
}

void PIXELS::VIEWS::OUTLINE::rings(
  GUI::Handle page, const String &id, const VIEWPORT::Window &part,
  Float scale) {
  auto [x, y, w, h] = ::rounded(part, scale);
  w = std::max(w, 1.0f);
  h = std::max(h, 1.0f);
  Whole number = 0;
  for (const Float out : ::RINGS)
    for (const Box &side :
         ::sides({x - out, y - out, w + out + out, h + out + out}))
      ::seated(page, ::numbered(id, number++), side, scale);
}

void PIXELS::VIEWS::OUTLINE::hide(GUI::Handle page, const String &id) {
  GUI::set(page, id.c_str(), GUI::Visibility{false});
}

void PIXELS::VIEWS::OUTLINE::hide(
  GUI::Handle page, const String &id, Whole count) {
  for (Whole number = 0; number < count; ++number)
    hide(page, ::numbered(id, number));
}
