// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.hex.hpp"

#include <algorithm>
#include <cctype>
#include <climits>
#include <charconv>
#include <format>

namespace {
using namespace PIXELS::PALETTE;

constexpr Char SIGN = '#';
constexpr Whole THREE = 3, FOUR = 4, SIX = 6, EIGHT = 8;
constexpr Whole RED = 24, GREEN = 16, BLUE = 8;
constexpr Integer BASE = 16;
constexpr STRING::Hot OPAQUE = "ff";

auto digit(Char sign) -> Flag {
  return std::isxdigit(static_cast<unsigned char>(sign)) != 0;
}

auto lettered(Char sign) -> Flag {
  const auto byte = static_cast<unsigned char>(sign);
  return byte > SCHAR_MAX || std::isalnum(byte) != 0 || sign == '_';
}

auto whole(const String &digits) -> String {
  if (!std::ranges::all_of(digits, ::digit)) return {};
  if (digits.size() == ::SIX) return digits + ::OPAQUE;
  if (digits.size() == ::EIGHT) return digits;
  if (digits.size() != ::THREE && digits.size() != ::FOUR) return {};
  String whole;
  for (const Char one : digits) whole += {one, one};
  return digits.size() == ::THREE ? whole + ::OPAQUE : whole;
}

}  // namespace

auto PIXELS::PALETTE::HEX::written(Colour colour, Flag clear) -> String {
  const auto [red, green, blue, alpha] = colour;
  const String solid = std::format("{:02x}{:02x}{:02x}", red, green, blue);
  return clear ? std::format("{}{:02x}", solid, alpha) : solid;
}

auto PIXELS::PALETTE::HEX::written(const Palette &palette) -> String {
  String text;
  for (const auto &[red, green, blue, name] : palette.swatches)
    text += written({red, green, blue, WHOLE}, false) + "\n";
  return text;
}

auto PIXELS::PALETTE::HEX::colour(const String &text, Colour &colour) -> Flag {
  const String digits =
    ::whole(text.starts_with(::SIGN) ? text.substr(1) : text);
  if (digits.empty()) return false;
  Word value = 0;
  std::from_chars(digits.data(), digits.data() + digits.size(), value, ::BASE);
  colour = {
    Channel(value >> ::RED), Channel(value >> ::GREEN),
    Channel(value >> ::BLUE), Channel(value)};
  return true;
}

auto PIXELS::PALETTE::HEX::read(const String &text) -> Read {
  Read read;
  for (Whole at = 0; at < text.size();) {
    const Flag marked = text[at] == ::SIGN;
    Whole end = at + (marked ? 1 : 0);
    while (end < text.size() && ::lettered(text[end])) ++end;
    const String piece = text.substr(at, end - at);
    at = std::max(end, at + 1);
    if (piece.empty()) continue;
    Colour found;
    if ((marked || piece.size() >= ::SIX) && colour(piece, found))
      read.swatches.push_back({found.red, found.green, found.blue, {}});
    else
      ++read.passed;
  }
  return read;
}

auto PIXELS::PALETTE::HEX::listed(const Vector<String> &lines) -> Read {
  Read read;
  for (const String &line : lines) {
    const String piece = STRING::trim(line);
    Colour found;
    if (piece.size() >= ::SIX && colour(piece, found))
      read.swatches.push_back({found.red, found.green, found.blue, {}});
    else
      ++read.passed;
  }
  return read;
}
