// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../palette.hpp"

namespace PIXELS::VIEWS::SHELF {

constexpr STRING::Hot NAME = "shelf";

void raise();

void fetch(const String &path);

void write(const String &path);

void keep();

void keepas();

void renamed(const PIXELS::PALETTE::Palette &palette, const String &name);

void remove();

namespace GET {

auto marked() -> Whole;

auto able() -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::SHELF
