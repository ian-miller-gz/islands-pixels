// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../viewport.hpp"

namespace PIXELS::VIEWS::PREVIEW {

constexpr STRING::Hot VIEW = "preview";
constexpr STRING::Hot BOARD = "preview.board";

void choose(Whole region, Whole size);

void turn(Whole region, Integer turns);

void stand(Whole region, VIEWPORT::Point middle);

void follow(Whole region);

namespace GET {

auto shown(Whole region) -> Flag;

auto canvas(Whole region) -> Whole;

auto chosen(Whole region) -> Whole;

auto scale(Whole region) -> Whole;

auto middle(Whole region) -> VIEWPORT::Point;

auto corner(Whole region) -> VIEWPORT::Point;

auto window(Whole region) -> VIEWPORT::Window;

}  // namespace GET

}  // namespace PIXELS::VIEWS::PREVIEW
