// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "viewport.hpp"

namespace PIXELS::VIEWPORT::PREVIEW {

constexpr Whole SIZES[] = {1, 2, 3, 4};

constexpr Whole BEST = 0;

auto best(Size picture, Span screen) -> Whole;

auto scale(Whole chosen, Size picture, Span screen) -> Whole;

auto stepped(Whole chosen, Whole scale, Integer turns) -> Whole;

auto middle(Size picture, Span screen, Whole scale, Point canvas) -> Point;

auto corner(Point middle, Point body, Span screen, Whole scale) -> Point;

auto seen(const Window &canvas, Size picture) -> Flag;

auto cut(const Window &canvas, Size picture) -> Window;

}  // namespace PIXELS::VIEWPORT::PREVIEW
