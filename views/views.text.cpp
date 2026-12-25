// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../text.hpp"
#include "views.hearing.hpp"
#include "views.roster.hpp"
#include "views.text.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr std::string_view HINT = ".hint";
constexpr std::string_view BAR = ".bar";
constexpr STRING::Hot KEY = ".key", HOLED = " ({})";
constexpr Char GAP = ' ';

auto lettered(const String &control) -> String {
  for (const ROSTER::Tool &tool : ROSTER::GET::tools())
    if (control == tool.button) return HEARING::spelled(tool.key);
  return {};
}

auto struck(const String &control) -> String {
  const String id = control + ::KEY;
  if (!PIXELS::TEXT::stated(id)) return ::lettered(control);
  const String &named = PIXELS::TEXT::get(id);
  const Whole gap = named.find(::GAP);
  return HEARING::spelled(named.substr(0, gap), named.substr(gap + 1));
}

auto filled(const String &id, const String &text) -> String {
  if (!id.ends_with(::HINT)) return text;
  String control = id.substr(0, id.size() - ::HINT.size());
  if (control.ends_with(::BAR)) control.resize(control.size() - ::BAR.size());
  return VIEWS::TEXT::told(id, ::struck(control));
}

}  // namespace

void PIXELS::VIEWS::TEXT::lay(GUI::Handle page) {
  if (page == GUI::NONE) return;
  for (const auto &[id, text] : PIXELS::TEXT::GET::rows())
    GUI::set(page, id.c_str(), GUI::Text{::filled(id, text)});
}

auto PIXELS::VIEWS::TEXT::told(const String &id, const String &key) -> String {
  const String &text = PIXELS::TEXT::get(id);
  const Whole hole = text.find(::HOLED);
  if (hole == String::npos) return text;
  return key.empty() ? text.substr(0, hole) : PIXELS::TEXT::fill(id, {key});
}
