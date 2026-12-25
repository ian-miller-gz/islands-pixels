// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "palette.hpp"

namespace PIXELS::PALETTE::LIBRARY {

constexpr STRING::Hot FILE = "palettes.txt";

auto open(STRING::Hot assets) -> Status;

auto load(const Vector<Byte> &bytes) -> Status;

namespace GET {

auto palettes() -> const Vector<Palette> &;

}  // namespace GET

}  // namespace PIXELS::PALETTE::LIBRARY
