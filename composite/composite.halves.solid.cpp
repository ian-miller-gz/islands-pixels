// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <bit>
#include <cstdint>
#include <cstring>

#include "composite.halves.solid.hpp"
#include "composite.solid.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;

using Lanes = std::uint64_t;
constexpr Whole DOUBLED = 2;

constexpr Whole LOT = 16;

void means(const Lanes *sums, Whole power, Colour *to) {
  std::array<std::uint16_t, LOT * sizeof(Colour)> lanes;
  std::array<Channel, LOT * sizeof(Colour)> bytes;
  const std::uint16_t half = std::uint16_t(1U << (power - 1));
  std::memcpy(lanes.data(), sums, sizeof(lanes));
  for (Whole at = 0; at < bytes.size(); ++at)
    bytes[at] = Channel(std::uint16_t(lanes[at] + half) >> power);
  std::memcpy(to, bytes.data(), sizeof(bytes));
}

auto added(const Colour *rows) -> std::array<Lanes, SIDE> {
  const auto *one = reinterpret_cast<const Channel *>(rows);
  const auto *other = reinterpret_cast<const Channel *>(rows + SIDE);
  std::array<std::uint16_t, SIDE * sizeof(Colour)> sums;
  for (Whole at = 0; at < sums.size(); ++at)
    sums[at] = std::uint16_t(one[at] + other[at]);
  return std::bit_cast<std::array<Lanes, SIDE>>(sums);
}

void halved(const Pixels &pixels, Lanes *to) {
  for (Whole y = 0; y < SIDE; y += 2) {
    const auto row = ::added(pixels.data() + y * SIDE);
    for (Whole x = 0; x < SIDE; x += 2) *to++ = row[x] + row[x + 1];
  }
}

void halved(Vector<Lanes> &sums, Whole side) {
  Lanes *to = sums.data();
  for (Whole y = 0; y < side; y += 2) {
    const Lanes *one = sums.data() + y * side, *other = one + side;
    for (Whole x = 0; x < side; x += 2)
      *to++ = one[x] + one[x + 1] + other[x] + other[x + 1];
  }
}

}  // namespace

auto PIXELS::COMPOSITE::covering(const Tile &tile, Size inside) -> Flag {
  return tile && inside == Size{SIDE, SIDE} && MIXES::solid(*tile);
}

auto PIXELS::COMPOSITE::solid(const Pixels &pixels, Whole times) -> Halves {
  Halves halves;
  Vector<Lanes> sums(SIDE / 2 * (SIDE / 2));
  ::halved(pixels, sums.data());
  for (Whole time = 0, side = SIDE / 2; time < times; ++time, side /= 2) {
    if (time > 0) ::halved(sums, side * 2);
    const Whole count = side * side;
    Vector<Colour> &picture = halves.pictures[time];
    picture.resize(count);
    for (Whole place = 0; place < count; place += LOT)
      ::means(sums.data() + place, DOUBLED * (time + 1), &picture[place]);
  }
  return halves;
}
