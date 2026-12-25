// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.ink.hpp"

#include <charconv>

namespace {
constexpr Whole DIGITS = 9;
constexpr Integer HEX = 16;
constexpr Whole RED = 24, GREEN = 16, BLUE = 8;
}  // namespace

auto PIXELS::COMMANDS::inked(const String &said)
  -> std::optional<PALETTE::Colour> {
  using PALETTE::Channel;
  if (said.size() != ::DIGITS || said.front() != '#') return std::nullopt;
  Word value = 0;
  const Char *end = said.data() + said.size();
  const auto read = std::from_chars(said.data() + 1, end, value, ::HEX);
  if (read.ec != std::errc{} || read.ptr != end) return std::nullopt;
  return PALETTE::Colour{
    Channel(value >> ::RED), Channel(value >> ::GREEN),
    Channel(value >> ::BLUE), Channel(value)};
}
