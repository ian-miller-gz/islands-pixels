// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "layers.order.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LAYERS::Press;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace STACK = PICTURE::STACK;

constexpr STRING::Hot NAME = "order", LINE = "layers.drop";
constexpr STRING::Hot LIMIT = "note.limit";

struct Pull {
  Whole document = 0, layer = 0;
  Flag copy = false, free = false;
};
Pull pull;

void landed(Whole gap) {
  const auto [document, layer, copy, free] = std::exchange(::pull, {});
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (copy && picture.layers.size() >= STACK::MOST)
    return FOOT::note(FOOT::TOLD, ::LIMIT);
  const Whole row = TOOLS::CARRY::landed(STACK::row(picture, layer), gap);
  static_cast<void>(LAYERS::edit(
    document, [copy, layer, gap, row](const PICTURE::Picture &picture) {
      return copy ? STACK::lent(picture, layer, gap)
                  : STACK::moved(picture, layer, row);
    }));
}

auto wants(const Press &press) -> Flag {
  return press.travelled &&
         (press.cell == LAYERS::THUMB || press.cell == LAYERS::TITLE);
}

void turned(const Press &press) {
  if (::pull.document == 0)
    ::pull = {
      press.document, press.layer, press.control,
      PIECE::GET::idle(press.document)};
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(press.document);
  CARRY::Drop drop;
  if (::pull.free)
    drop = CARRY::turn(
      {.document = LAYERS::GET::page(),
       .list = LAYERS::LIST,
       .line = ::LINE,
       .count = picture.layers.size(),
       .from = STACK::row(picture, press.layer),
       .copy = ::pull.copy,
       .closed = press.closed},
      press.from);
  if (drop.landed) return ::landed(drop.gap);
  if (press.closed) ::pull = {};
}

void dropped() {
  ::pull = {};
  CARRY::drop();
}

void told(const DOCUMENTS::Told &told) {
  if (told.document == ::pull.document && ::pull.free)
    static_cast<void>(LAYERS::drop());
}

const Flag filed =
  LAYERS::offer(
    {.name = ::NAME, .wants = ::wants, .turn = ::turned, .drop = ::dropped}) &&
  DOCUMENTS::offer({.name = "layers.order", .told = ::told});

}  // namespace

auto PIXELS::VIEWS::LAYERS::carried() -> Carried {
  return ::pull.free ? Carried{::pull.layer, ::pull.copy} : Carried{};
}

auto PIXELS::VIEWS::LAYERS::lifted(Whole layer) -> Flag {
  return ::pull.free && !::pull.copy && ::pull.layer == layer;
}
