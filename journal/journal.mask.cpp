// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <memory>

#include "journal.tile.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
using JOURNAL::BYTES::Body;

constexpr Whole WIDE = sizeof(Row);
using Packed = std::array<Byte, SIDE * WIDE>;

void rowed(JOURNAL::Bytes &out, const Rows &rows) {
  JOURNAL::Bytes bytes;
  Row above = 0;
  for (const Row row : rows) {
    JOURNAL::BYTES::fixed(bytes, row ^ above, ::WIDE);
    above = row;
  }
  JOURNAL::runs(out, bytes.data(), bytes.size());
}

auto rowed(Body &body) -> Rows {
  ::Packed bytes{};
  Rows rows{};
  Row above = 0;
  JOURNAL::runs(body, bytes.data(), bytes.size());
  for (Whole y = 0; y < SIDE; ++y)
    rows[y] = above ^= JOURNAL::BYTES::fixed(bytes.data() + y * ::WIDE, ::WIDE);
  return rows;
}

}  // namespace

void PIXELS::JOURNAL::mask(Bytes &out, const Mask &mask) {
  Vector<Whole> tiles;
  for (const auto &[tile, rows] : mask.tiles) tiles.push_back(tile);
  std::ranges::sort(tiles);
  BYTES::whole(out, mask.size.w);
  BYTES::whole(out, mask.size.h);
  BYTES::whole(out, tiles.size());
  for (const Whole tile : tiles) {
    BYTES::whole(out, tile);
    ::rowed(out, rows(mask, tile));
  }
}

auto PIXELS::JOURNAL::mask(Body &body) -> Selection {
  Mask mask;
  mask.size.w = BYTES::whole(body, 1, MOST);
  mask.size.h = BYTES::whole(body, 1, MOST);
  const Whole most = tiles(mask.size);
  Whole least = 0;
  for (Whole left = BYTES::whole(body, 0, most); left > 0; --left) {
    const Whole tile = BYTES::whole(body, least, most - 1);
    const Rows rows = ::rowed(body);
    if (!body.good) return nullptr;
    put(mask, tile, rows);
    least = tile + 1;
  }
  return body.good ? std::make_shared<const Mask>(std::move(mask)) : nullptr;
}
