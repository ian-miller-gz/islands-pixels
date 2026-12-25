// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.light.hpp"

#include <array>
#include <limits>

namespace {
using namespace PIXELS;
using CONVERT::LIGHT::Level;
using PALETTE::Channel;

constexpr Whole LEVELS = Whole{std::numeric_limits<Level>::max()} + 1;
constexpr Whole BYTES = PALETTE::WHOLE + 1;
constexpr Float BRIGHTEST = Float(LEVELS - 1), HALF = 0.5f;

auto leveled() -> std::array<Level, ::BYTES> {
  std::array<Level, ::BYTES> levels{};
  for (Whole byte = 0; byte < ::BYTES; ++byte)
    levels[byte] = Level(
      PALETTE::LIGHT::light({.red = Channel(byte)}).red * ::BRIGHTEST + ::HALF);
  return levels;
}

auto lowered() -> std::array<Channel, ::LEVELS> {
  std::array<Channel, ::LEVELS> channels{};
  for (Whole level = 0; level < ::LEVELS; ++level)
    channels[level] =
      PALETTE::LIGHT::colour({.red = Float(level) / ::BRIGHTEST}, 0).red;
  return channels;
}

}  // namespace

auto PIXELS::CONVERT::LIGHT::levels() -> const Level* {
  static const auto levels = ::leveled();
  return levels.data();
}

auto PIXELS::CONVERT::LIGHT::level(Channel channel) -> Level {
  return levels()[channel];
}

auto PIXELS::CONVERT::LIGHT::channels() -> const Channel* {
  static const auto channels = ::lowered();
  return channels.data();
}

auto PIXELS::CONVERT::LIGHT::channel(Level level) -> Channel {
  return channels()[level];
}
