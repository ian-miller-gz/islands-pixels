// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.fewer.hpp"

#include <utility>

namespace {
using namespace PIXELS;
using VIEWS::PALETTE::FEWER::Work;
namespace COLOURS = CONVERT::COLOURS;
namespace QUANTIZE = CONVERT::QUANTIZE;

void gather(Work &work) {
  const PICTURE::Tiles &tiles = work.layers[work.layer];
  if (const PICTURE::Tile &tile = PICTURE::at(tiles, work.tile))
    COLOURS::add(work.colours, tile->data(), tile->size());
  if (++work.tile < PICTURE::tiles(tiles.size) && tiles.table) return;
  work.tile = 0;
  ++work.layer;
}

}  // namespace

auto PIXELS::VIEWS::PALETTE::FEWER::begin(const PICTURE::Picture &picture)
  -> Work {
  Work work;
  for (const PICTURE::Layer &layer : picture.layers)
    work.layers.push_back(layer.tiles);
  return work;
}

auto PIXELS::VIEWS::PALETTE::FEWER::turn(Work &work, Whole tiles) -> Flag {
  if (work.making) return QUANTIZE::turn(*work.making);
  for (; tiles > 0 && work.layer < work.layers.size(); --tiles) ::gather(work);
  if (work.layer < work.layers.size()) return false;
  work.making = QUANTIZE::make(work.colours, PIXELS::PALETTE::MOST);
  work.colours = {};
  return false;
}

auto PIXELS::VIEWS::PALETTE::FEWER::done(const Work &work)
  -> Vector<PIXELS::PALETTE::Swatch> {
  return QUANTIZE::done(*work.making).swatches;
}
