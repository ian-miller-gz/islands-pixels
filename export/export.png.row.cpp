// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>

#include "export.png.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::EXPORT;
using PICTURE::Colour;

constexpr Byte ABOVE = 2;

template <Whole WIDE>
void pixel(
  Vector<Byte> &bytes, const std::array<Byte, WIDE> &pixel, Whole times) {
  for (Whole each = 0; each < times; ++each)
    bytes.insert(bytes.end(), pixel.begin(), pixel.end());
}

void full(
  Vector<Byte> &bytes, const Vector<Colour> &row, const PNG::Look &look) {
  for (const Colour &colour : row)
    ::pixel(
      bytes, std::bit_cast<std::array<Byte, sizeof(Colour)>>(plain(colour)),
      look.scale);
}

void indexed(
  Vector<Byte> &bytes, const Vector<Colour> &row, const PNG::Look &look) {
  Colour last;
  std::array<Byte, 1> index{};
  Flag known = false;
  for (const Colour &pixel : row) {
    if (const Colour colour = plain(pixel); !known || colour != last) {
      const auto at = std::ranges::lower_bound(look.colours, colour, before);
      index = {std::bit_cast<Byte>(uint8_t(at - look.colours.begin()))};
      last = colour;
      known = true;
    }
    ::pixel(bytes, index, look.scale);
  }
}

}  // namespace

void PIXELS::EXPORT::PNG::row(Work &work, const Vector<Colour> &row) {
  const Flag many = work.look.colours.empty();
  Vector<Byte> bytes;
  bytes.reserve(1 + row.size() * work.look.scale * (many ? sizeof(Colour) : 1));
  bytes.push_back({});
  (many ? ::full : ::indexed)(bytes, row, work.look);
  DEFLATE::feed(work.stream, bytes);
  std::ranges::fill(bytes, Byte{});
  bytes.front() = ::ABOVE;
  for (Whole each = 1; each < work.look.scale; ++each)
    DEFLATE::feed(work.stream, bytes);
  packed(work, false);
}
