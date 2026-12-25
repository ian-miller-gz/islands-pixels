// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <string_view>

#include "palette.gpl.hpp"
#include "palette.gpl.internal.hpp"
#include "palette.names.hpp"

namespace {
using namespace PIXELS;

constexpr std::string_view ENDS = "\r\n";
constexpr Whole ACROSS = 8;

auto ended(const String &text, Whole from) -> std::string_view {
  const Whole end = std::min(text.find_first_of(::ENDS, from), text.size());
  const Flag pair = text.substr(end, ::ENDS.size()) == ::ENDS;
  return std::string_view(text).substr(end, pair ? ::ENDS.size() : 1);
}

}  // namespace

auto PIXELS::PALETTE::GPL::named(const String &line) -> Whole {
  for (const std::string_view stated : {NAME, STATED})
    if (line.starts_with(stated)) return stated.size();
  return 0;
}

auto PIXELS::PALETTE::GPL::written(const Palette &palette) -> String {
  String text = std::format(
    "{}\n{} {}\n{} {}\n", FIRST, NAME, NAMES::clean(palette.name), COLUMNS,
    ::ACROSS);
  if (!palette.machine.empty())
    text += std::format("{} {}\n", MACHINE, NAMES::clean(palette.machine));
  text += std::format("{}\n", REMARK);
  for (const auto &[red, green, blue, name] : palette.swatches) {
    const String said = NAMES::clean(name);
    text += std::format("{:3d} {:3d} {:3d}", red, green, blue);
    text += (said.empty() ? said : "\t" + said) + "\n";
  }
  return text;
}

auto PIXELS::PALETTE::GPL::renamed(const String &text, const String &name)
  -> String {
  const String line = std::format("{} {}", NAME, name);
  const std::string_view first = ::ended(text, 0);
  const Whole second = Whole(first.data() - text.data()) + first.size();
  for (Whole at = second; at < text.size();) {
    const std::string_view end = ::ended(text, at);
    const Whole last = Whole(end.data() - text.data());
    if (named(text.substr(at, last - at)) != 0)
      return text.substr(0, at) + line + text.substr(last);
    at = last + end.size();
  }
  const String next = first.empty() ? "\n" : String(first);
  return text.substr(0, second) + (first.empty() ? next : "") + line + next +
         text.substr(second);
}
