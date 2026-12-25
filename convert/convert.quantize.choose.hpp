// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.quantize.match.hpp"

namespace PIXELS::CONVERT::QUANTIZE {

void choose(
  Matching &matching,
  const std::array<PALETTE::Colour, PALETTE::OKLAB::LANES> &colours,
  Choices &choices);

}  // namespace PIXELS::CONVERT::QUANTIZE
