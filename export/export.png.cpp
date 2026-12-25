// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "export.png.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::EXPORT::PNG;

constexpr Whole GAMMA = 45455;
constexpr STRING::Cold SIGN = "\x89PNG\r\n\x1A\n";

}  // namespace

auto PIXELS::EXPORT::PNG::most(PICTURE::Size size) -> Whole {
  return std::clamp(WIDEST / std::max(size.w, size.h), Whole{1}, MOST);
}

auto PIXELS::EXPORT::PNG::begin(const Look &look) -> Work {
  Work work;
  work.look = look;
  work.stream = DEFLATE::begin();
  std::ranges::sort(work.look.colours, before);
  work.made.assign(::SIGN.begin(), ::SIGN.end());
  chunk(work, "IHDR", header(work.look));
  chunk(work, "sRGB", {Byte{}});
  Vector<Byte> gamma;
  number(gamma, ::GAMMA);
  chunk(work, "gAMA", gamma);
  if (!work.look.colours.empty()) colours(work);
  return work;
}

void PIXELS::EXPORT::PNG::end(Work &work) {
  DEFLATE::end(work.stream);
  packed(work, true);
  chunk(work, "IEND", {});
}

auto PIXELS::EXPORT::PNG::ready(Work &work) -> Vector<Byte> {
  return std::exchange(work.made, {});
}
