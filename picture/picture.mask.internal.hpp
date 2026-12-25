// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.mask.hpp"

namespace PIXELS::PICTURE {

auto gathered(const Mask &mask, Cell from) -> Rows;

}  // namespace PIXELS::PICTURE
