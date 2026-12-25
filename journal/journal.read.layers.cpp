// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.taken.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::JOURNAL;
using BYTES::Body;
using PICTURE::Layer;
using PICTURE::Picture;

auto facts(Body &body) -> PICTURE::Facts {
  PICTURE::Facts facts;
  facts.name = PARTS::name(body);
  const Whole marks = BYTES::whole(body, 0, PARTS::SHOWN | PARTS::LOCKED);
  facts.shown = (marks & PARTS::SHOWN) != 0;
  facts.locked = (marks & PARTS::LOCKED) != 0;
  facts.opacity = PICTURE::Channel(BYTES::whole(body, 0, PALETTE::WHOLE));
  facts.blend =
    PICTURE::Blend(BYTES::whole(body, PICTURE::NORMAL, PICTURE::LIGHTEN));
  return facts;
}

auto layer(PARTS::Taking &taking, const Picture &before, const Picture &after)
  -> Layer {
  Body &body = taking.body;
  const Whole number = BYTES::whole(body, 1, after.next - 1);
  const Whole old = PICTURE::place(before, number);
  Layer layer = old == NONE ? Layer{} : before.layers[old];
  layer.number = number;
  const Whole marks = BYTES::whole(body, 0, PARTS::FACTS | PARTS::TILES);
  if ((marks & PARTS::FACTS) != 0) layer.facts = ::facts(body);
  if ((marks & PARTS::TILES) != 0) layer.tiles = PARTS::table(taking);
  if (PICTURE::place(after, number) != NONE) BYTES::refuse(body);
  return layer;
}

}  // namespace

void PIXELS::JOURNAL::PARTS::layers(
  PARTS::Taking &taking, const Picture &before, Picture &after) {
  after.layers.clear();
  for (Whole left = BYTES::whole(taking.body, 1, PICTURE::LAYERS);
       left > 0 && taking.body.good; --left)
    after.layers.push_back(::layer(taking, before, after));
}
