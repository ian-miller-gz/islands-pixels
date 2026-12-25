// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <cstring>

#include "journal.tile.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using JOURNAL::BYTES::Body;
using Unpack = void (*)(Body &, Pixels &);

void copied(Body &body, void *to, Whole count) {
  const Byte *at = JOURNAL::BYTES::raw(body, count);
  if (at != nullptr) std::memcpy(to, at, count);
}

void one(Body &body, Pixels &pixels) {
  Colour colour;
  ::copied(body, &colour, JOURNAL::DEEP);
  pixels.fill(colour);
}

void own(Body &body, Pixels &pixels) {
  std::array<Colour, PALETTE::MOST> colours{};
  std::array<Byte, JOURNAL::PLACES> numbers{};
  const Whole count = JOURNAL::BYTES::whole(body, 1, colours.size());
  ::copied(body, colours.data(), count * JOURNAL::DEEP);
  JOURNAL::runs(body, numbers.data(), numbers.size());
  for (Whole place = 0; place < numbers.size() && body.good; ++place) {
    if (place >= SIDE) numbers[place] ^= numbers[place - SIDE];
    const Whole number = std::uint8_t(numbers[place]);
    if (number >= count) JOURNAL::BYTES::refuse(body);
    pixels[place] = colours[number];
  }
}

void plain(Body &body, Pixels &pixels) {
  ::copied(body, pixels.data(), sizeof(Pixels));
}

constexpr Unpack WAYS[] = {::one, ::own, ::plain};

}  // namespace

auto PIXELS::JOURNAL::tile(Body &body) -> Tile {
  Pixels pixels;
  const Whole way = BYTES::whole(body, ONE, PLAIN);
  if (body.good) ::WAYS[way](body, pixels);
  if (!body.good) return nullptr;
  Tile made = PICTURE::tile(pixels);
  if (!made) BYTES::refuse(body);
  return made;
}
