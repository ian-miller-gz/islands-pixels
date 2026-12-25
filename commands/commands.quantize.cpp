// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <iterator>
#include <optional>
#include <ranges>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
namespace QUANTIZE = CONVERT::QUANTIZE;
using SESSION::CONVERT::Wanted;

constexpr STRING::Hot USE =
  "quantize <count | colour,colour> [2x2 | 4x4 | 8x8 | diffusion] [strength]";
constexpr Whole COLOURS = 1, DITHER = 2, STRENGTH = 3;
constexpr Whole DIGITS = 6;
constexpr char COMMA = ',';

struct Named {
  STRING::Hot name = "";
  QUANTIZE::Dither dither = QUANTIZE::NONE;
  Whole side = 0;
};
constexpr Named DITHERS[] = {
  {"2x2", QUANTIZE::ORDERED, 2},
  {"4x4", QUANTIZE::ORDERED, 4},
  {"8x8", QUANTIZE::ORDERED, 8},
  {"diffusion", QUANTIZE::DIFFUSION, 0}};

auto numbered(const String &text) -> std::optional<Whole> {
  Whole number = 0;
  const Char *end = text.data() + text.size();
  const auto read = std::from_chars(text.data(), end, number);
  if (read.ec != std::errc{} || read.ptr != end) return {};
  return number;
}

auto coloured(const String &text, PALETTE::Palette &palette) -> Flag {
  for (const auto piece : std::views::split(text, COMMA)) {
    PALETTE::Colour colour;
    if (!PALETTE::HEX::colour(String(std::string_view(piece)), colour))
      return false;
    palette.swatches.push_back(PALETTE::swatch(colour));
  }
  return palette.swatches.size() <= PALETTE::MOST;
}

auto counted(const String &text, Wanted &wanted) -> Flag {
  const auto number = ::numbered(text);
  if (!number || text.size() >= ::DIGITS)
    return ::coloured(text, wanted.palette);
  wanted.count = *number;
  return *number >= QUANTIZE::LEAST && *number <= QUANTIZE::MOST;
}

auto dithered(const Vector<String> &said, QUANTIZE::Choice &choice) -> Flag {
  if (said.size() <= ::DITHER) return true;
  const auto *named = std::ranges::find(
    ::DITHERS, std::string_view(said[::DITHER]),
    [](const Named &one) { return std::string_view(one.name); });
  if (named == std::end(::DITHERS)) return false;
  const Whole resting = QUANTIZE::STRENGTHS[named->dither];
  const auto strength =
    said.size() > ::STRENGTH ? ::numbered(said[::STRENGTH]) : resting;
  if (!strength || *strength > QUANTIZE::FULL) return false;
  choice = {named->dither, QUANTIZE::squares(named->side), *strength};
  return said.size() <= ::STRENGTH + 1;
}

void quantized(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  Wanted wanted;
  if (
    said.size() <= ::COLOURS || !::counted(said[::COLOURS], wanted) ||
    !::dithered(said, wanted.choice))
    return COMMANDS::refused(session, ::USE);
  if (const String why = VIEWS::CONVERSION::begin(wanted); !why.empty())
    COMMANDS::refused(session, why);
}

const Flag filed = COMMANDS::offer({"quantize", "", ::USE, ::quantized});

}  // namespace
