// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.file.hpp"

#include <string_view>
#include <utility>

#include "palette.gpl.hpp"
#include "palette.hex.hpp"
#include "palette.names.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PALETTE;

constexpr std::string_view MARK = "\xEF\xBB\xBF", ENDS = "\r\n";

auto lines(const Vector<Byte> &bytes) -> Vector<String> {
  const String text(bytes.begin(), bytes.end());
  Vector<String> lines;
  Whole at = text.starts_with(::MARK) ? ::MARK.size() : 0;
  while ((at = text.find_first_not_of(::ENDS, at)) != String::npos) {
    const Whole end = text.find_first_of(::ENDS, at);
    lines.push_back(text.substr(at, end - at));
    at = end;
  }
  return lines;
}

auto shown(const Vector<String> &lines, const HEX::Read &read) -> FILING::Form {
  if (GPL::met(lines)) return FILING::GPL;
  const Whole found = read.swatches.size();
  return found > 0 && found >= read.passed ? FILING::HEX : FILING::NEITHER;
}

auto held(FILING::Read read, const String &stem) -> FILING::Read {
  Vector<Swatch> &swatches = read.palette.swatches;
  if (swatches.empty()) return {};
  if (swatches.size() > MOST) {
    read.left = swatches.size() - MOST;
    swatches.resize(MOST);
  }
  if (read.palette.name.empty()) read.palette.name = NAMES::clean(stem);
  return read;
}

}  // namespace

auto PIXELS::PALETTE::FILING::form(const Vector<Byte> &bytes) -> Form {
  const Vector<String> lines = ::lines(bytes);
  return ::shown(lines, PALETTE::HEX::listed(lines));
}

auto PIXELS::PALETTE::FILING::read(
  const Vector<Byte> &bytes, const String &stem) -> Read {
  const Vector<String> lines = ::lines(bytes);
  PALETTE::HEX::Read hex = PALETTE::HEX::listed(lines);
  const Form form = ::shown(lines, hex);
  if (form == NEITHER) return {};
  if (form == HEX)
    return ::held({{{}, std::move(hex.swatches)}, form, hex.passed}, stem);
  PALETTE::GPL::Read gpl = PALETTE::GPL::read(lines);
  return ::held({std::move(gpl.palette), form, gpl.passed}, stem);
}

auto PIXELS::PALETTE::FILING::written(const Palette &palette, Form form)
  -> String {
  if (form == HEX) return PALETTE::HEX::written(palette);
  return form == GPL ? PALETTE::GPL::written(palette) : String();
}

auto PIXELS::PALETTE::FILING::normal(const Palette &palette) -> Palette {
  const String text = written(palette, GPL);
  return read({text.begin(), text.end()}, {}).palette;
}
