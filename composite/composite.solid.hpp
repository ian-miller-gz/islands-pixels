// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cstring>

#include "composite.mixes.hpp"

namespace PIXELS::COMPOSITE::MIXES {

using Mix = auto (*)(Part, Part) -> Part;

template <Mix mix>
constexpr auto opaque(PICTURE::Channel top, PICTURE::Channel under)
  -> PICTURE::Channel {
  return PICTURE::Channel(std::uint16_t(mix(top, under) + BYTE / 2) / BYTE);
}

template <Mix mix>
constexpr auto opaque(PICTURE::Colour top, PICTURE::Colour under)
  -> PICTURE::Colour {
  return {
    opaque<mix>(top.red, under.red), opaque<mix>(top.green, under.green),
    opaque<mix>(top.blue, under.blue), PALETTE::WHOLE};
}

inline auto solid(const PICTURE::Pixels &pixels) -> Flag {
  std::uint32_t all = ~std::uint32_t{0};
  std::array<std::uint32_t, PICTURE::SIDE> row;
  for (Whole y = 0; y < PICTURE::SIDE; ++y) {
    std::memcpy(row.data(), pixels.data() + y * PICTURE::SIDE, sizeof(row));
    for (const std::uint32_t one : row) all &= one;
  }
  return std::bit_cast<PICTURE::Colour>(all).alpha == PALETTE::WHOLE;
}

template <Mix mix>
void solidly(PICTURE::Pixels &under, const PICTURE::Pixels &top) {
  const auto *from = reinterpret_cast<const PICTURE::Channel *>(top.data());
  auto *to = reinterpret_cast<PICTURE::Channel *>(under.data());
  std::array<PICTURE::Channel, PICTURE::SIDE * sizeof(PICTURE::Colour)> row;
  for (Whole y = 0; y < PICTURE::SIDE;
       ++y, from += row.size(), to += row.size()) {
    for (Whole x = 0; x < row.size(); ++x) row[x] = opaque<mix>(from[x], to[x]);
    std::ranges::copy(row, to);
  }
}

}  // namespace PIXELS::COMPOSITE::MIXES
