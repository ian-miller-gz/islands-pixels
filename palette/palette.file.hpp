// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.hpp"

namespace PIXELS::PALETTE::FILING {

constexpr Whole LARGEST = 1 << 20;

enum Form { GPL, HEX, NEITHER };

struct Read {
  Palette palette;
  Form form = NEITHER;
  Whole passed = 0;
  Whole left = 0;
};

auto form(const Vector<Byte> &bytes) -> Form;

auto read(const Vector<Byte> &bytes, const String &stem) -> Read;

auto written(const Palette &palette, Form form) -> String;

auto normal(const Palette &palette) -> Palette;

auto fitted(const String &wanted) -> String;

auto named(const String &palette) -> String;

}  // namespace PIXELS::PALETTE::FILING
