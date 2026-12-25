// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../palette.hpp"

namespace PIXELS::VIEWS::COLOUR {

enum Kind { FIRST, SECOND, SWATCH };

struct Subject {
  Kind kind = FIRST;
  Whole document = 0, swatch = 0;
};

struct Rider {
  STRING::Hot name = "";
  void (*opened)(const Subject &subject) = nullptr;
  void (*turned)(const Subject &subject, PIXELS::PALETTE::Colour colour) =
    nullptr;
  auto (*kept)(const Subject &subject, const PIXELS::PALETTE::Swatch &swatch)
    -> Flag = nullptr;
  void (*dropped)(const Subject &subject) = nullptr;
  void (*wearing)(Whole document, PIXELS::PALETTE::Palette &palette) = nullptr;
};

auto offer(const Rider &rider) -> Flag;

}  // namespace PIXELS::VIEWS::COLOUR
