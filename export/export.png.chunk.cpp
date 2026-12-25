// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <bit>

#include "export.png.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::EXPORT::PNG;

constexpr Whole EIGHT = 8, NUMBER = 32, NAME = 4, PACKED = 65536;
constexpr uint8_t DEEP = 8, INDEXED = 3, RGBA = 6;

auto byte(uint8_t value) -> Byte { return std::bit_cast<Byte>(value); }

}  // namespace

void PIXELS::EXPORT::PNG::number(Vector<Byte> &bytes, Whole value) {
  for (Whole count = ::NUMBER; count > 0; count -= ::EIGHT)
    bytes.push_back(::byte(uint8_t(value >> (count - ::EIGHT) & 0xFF)));
}

void PIXELS::EXPORT::PNG::chunk(
  Work &work, STRING::Hot name, const Vector<Byte> &bytes) {
  number(work.made, bytes.size());
  work.made.insert(work.made.end(), name, name + ::NAME);
  work.made.insert(work.made.end(), bytes.begin(), bytes.end());
  number(
    work.made, PICTURE::checksum(
                 bytes.data(), bytes.size(), PICTURE::checksum(name, ::NAME)));
}

void PIXELS::EXPORT::PNG::packed(Work &work, Flag last) {
  const Vector<Byte> made = DEFLATE::ready(work.stream);
  Vector<Byte> &all = work.packed;
  all.insert(all.end(), made.begin(), made.end());
  Whole at = 0;
  while (all.size() - at >= ::PACKED || (last && at < all.size())) {
    const Whole end = std::min(at + ::PACKED, all.size());
    chunk(work, "IDAT", {all.data() + at, all.data() + end});
    at = end;
  }
  all.erase(all.begin(), all.begin() + std::ptrdiff_t(at));
}

auto PIXELS::EXPORT::PNG::header(const Look &look) -> Vector<Byte> {
  Vector<Byte> bytes;
  number(bytes, look.size.w * look.scale);
  number(bytes, look.size.h * look.scale);
  const uint8_t kind = look.colours.empty() ? ::RGBA : ::INDEXED;
  for (const uint8_t each : {::DEEP, kind, uint8_t{}, uint8_t{}, uint8_t{}})
    bytes.push_back(::byte(each));
  return bytes;
}

void PIXELS::EXPORT::PNG::colours(Work &work) {
  Vector<Byte> colours, opaque;
  for (const PICTURE::Colour &colour : work.look.colours) {
    for (const PICTURE::Channel each : {colour.red, colour.green, colour.blue})
      colours.push_back(::byte(each));
    if (colour.alpha != PALETTE::WHOLE) opaque.push_back(::byte(colour.alpha));
  }
  chunk(work, "PLTE", colours);
  if (!opaque.empty()) chunk(work, "tRNS", opaque);
}
