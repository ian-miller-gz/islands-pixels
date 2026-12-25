// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../convert.hpp"

namespace PIXELS::SESSION::FILE {

constexpr Whole LARGEST = Whole{1} << 30;

auto decoded(const Vector<Byte> &bytes) -> PIXELS::CONVERT::Raster;

auto coloured(const PIXELS::CONVERT::Raster &raster, const String &name)
  -> PALETTE::Palette;

}  // namespace PIXELS::SESSION::FILE
