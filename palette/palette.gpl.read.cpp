// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <optional>
#include <string_view>

#include "palette.gpl.hpp"
#include "palette.gpl.internal.hpp"
#include "palette.hex.hpp"
#include "palette.names.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PALETTE;

constexpr std::string_view SHEER = "RGBA", BETWEEN = " \t";
constexpr Whole SIX = 6, CHANNELS = 3;

auto counted(std::string_view &text) -> std::optional<Channel> {
  const Whole from = std::min(text.find_first_not_of(::BETWEEN), text.size());
  const Whole end = std::min(text.find_first_of(::BETWEEN, from), text.size());
  Channel number = 0;
  const Char *last = text.data() + end;
  const auto [at, refusal] = std::from_chars(text.data() + from, last, number);
  if (refusal != std::errc{} || at != last) return {};
  text.remove_prefix(end);
  return number;
}

auto repeats(const String &name, const Swatch &swatch) -> Flag {
  Colour colour;
  return name.size() >= ::SIX && HEX::colour(name, colour) &&
         colour.red == swatch.red && colour.green == swatch.green &&
         colour.blue == swatch.blue;
}

auto coloured(std::string_view line, Flag sheer) -> std::optional<Swatch> {
  Channel channels[::CHANNELS] = {};
  for (Channel &channel : channels) {
    const auto number = ::counted(line);
    if (!number) return {};
    channel = *number;
  }
  if (sheer) static_cast<void>(::counted(line));
  const auto [red, green, blue] = channels;
  Swatch swatch = {red, green, blue, NAMES::clean(String(line))};
  if (::repeats(swatch.name, swatch)) swatch.name.clear();
  return swatch;
}

auto silent(const String &line) -> Flag {
  return line.starts_with(GPL::REMARK) || line.starts_with(GPL::COLUMNS) ||
         line.starts_with(GPL::CHANNELS);
}

}  // namespace

auto PIXELS::PALETTE::GPL::met(const Vector<String> &lines) -> Flag {
  return !lines.empty() && STRING::trim(lines.front()) == FIRST;
}

auto PIXELS::PALETTE::GPL::read(const Vector<String> &lines) -> Read {
  Read read;
  Flag sheer = false;
  for (Whole at = 1; at < lines.size(); ++at) {
    const String line = STRING::trim(lines[at]);
    if (const Whole from = named(line); from != 0) {
      if (read.palette.name.empty())
        read.palette.name = NAMES::clean(line.substr(from));
    } else if (line.starts_with(MACHINE)) {
      read.palette.machine =
        NAMES::clean(line.substr(std::string_view(MACHINE).size()));
    } else if (::silent(line)) {
      sheer = sheer || (line.starts_with(CHANNELS) && line.ends_with(::SHEER));
    } else if (auto swatch = ::coloured(line, sheer)) {
      read.palette.swatches.push_back(std::move(*swatch));
    } else {
      ++read.passed;
    }
  }
  return read;
}
