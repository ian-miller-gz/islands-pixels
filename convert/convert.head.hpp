// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::CONVERT::HEAD {

enum Form { PNG, BMP, TGA, JPEG, NEITHER };

struct Head {
  Form form = NEITHER;
  Whole w = 0, h = 0;
  Whole turn = 1;
  auto operator==(const Head &) const -> Flag = default;
};

auto read(const Vector<Byte> &file) -> Head;

}  // namespace PIXELS::CONVERT::HEAD
