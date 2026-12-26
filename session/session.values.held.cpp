// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.values.held.hpp"

#include <algorithm>
#include <cmath>
#include <string_view>

namespace {
using namespace PIXELS;

constexpr Char BETWEEN = ' ', IS = '=', BELOW = '-';
constexpr STRING::Hot ENDS = "\r\n";

template <typename Number>
auto parsed(const String &text) -> std::optional<Number> {
  const Number one = STRING::number<Number>(text, Number{0});
  const Flag none = one != STRING::number<Number>(text, Number{1});
  return none ? std::nullopt : std::optional(one);
}

}  // namespace

auto PIXELS::SESSION::VALUES::held(const String &text, Whole least, Whole most)
  -> std::optional<Whole> {
  if (text.starts_with(::BELOW) && ::parsed<Float>(text)) return least;
  const Flag digits =
    !text.empty() && std::string_view("0123456789").contains(text.front());
  if (!digits) return std::nullopt;
  const auto number = ::parsed<Whole>(text);
  return std::clamp(number.value_or(most), least, most);
}

auto PIXELS::SESSION::VALUES::held(const String &text, Float least, Float most)
  -> std::optional<Float> {
  const auto number = ::parsed<Float>(text);
  if (!number || std::isnan(*number)) return std::nullopt;
  return std::clamp(*number, least, most);
}

auto PIXELS::SESSION::VALUES::lasting(const String &text) -> Flag {
  return text == STRING::trim(text) &&
         text.find_first_of(::ENDS) == String::npos;
}

void PIXELS::SESSION::VALUES::Writer::add(STRING::Hot name, Whole number) {
  if (!text.empty()) text += ::BETWEEN;
  text += name;
  text += ::IS;
  text += std::to_string(number);
}

auto PIXELS::SESSION::VALUES::Reader::find(
  STRING::Hot name, Whole least, Whole most) const -> std::optional<Whole> {
  for (const String &part : STRING::split(text, ::BETWEEN))
    if (const Whole at = part.find(::IS);
        at != String::npos && std::string_view(part).substr(0, at) == name)
      return held(part.substr(at + 1), least, most);
  return std::nullopt;
}
