// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.sized.hpp"

#include <algorithm>
#include <utility>

#include "../session.hpp"
#include "views.viewports.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FRAME = PICTURE::FRAME;

struct Standing {
  Whole document = 0;
  FRAME::Frame frame, from;
  FRAME::Place place;
};
Standing standing;

void told(const DOCUMENTS::Told &told) {
  const auto &[kind, before, after, corner] = told.edit;
  if (kind != PICTURE::FRAMED) return;
  const Flag back = told.way == DOCUMENTS::UNDONE;
  const Float sign = back ? 1.0f : -1.0f;
  VIEWPORTS::shift(
    told.document, {sign * Float(corner.x), sign * Float(corner.y)},
    back ? after.size : before.size);
  if (::standing.document == told.document)
    SIZED::stand(told.document, FRAME::whole(back ? before : after));
}

void closed(Whole document) {
  if (::standing.document == document) ::standing = {};
}

const Flag filed =
  DOCUMENTS::offer({.name = "sized", .told = ::told, .closed = ::closed});

auto held(Integer side) -> Whole {
  return Whole(std::clamp<Integer>(side, 1, FRAME::MOST));
}

}  // namespace

void PIXELS::VIEWS::SIZED::stand(Whole document, const Frame &frame) {
  const Place place =
    ::standing.document == document ? ::standing.place : Place{};
  ::standing = {document, frame, frame, place};
}

void PIXELS::VIEWS::SIZED::size(Integer w, Integer h) {
  ::standing.frame =
    FRAME::placed(::standing.from, ::held(w), ::held(h), ::standing.place);
}

void PIXELS::VIEWS::SIZED::place(Place place) {
  auto &[document, frame, from, chosen] = ::standing;
  chosen = place;
  from = GET::whole(document);
  frame = FRAME::placed(from, frame.w, frame.h, place);
}

auto PIXELS::VIEWS::SIZED::drop() -> Flag {
  return std::exchange(::standing, {}).document != 0;
}

auto PIXELS::VIEWS::SIZED::GET::document() -> Whole {
  return ::standing.document;
}

auto PIXELS::VIEWS::SIZED::GET::stands(Whole document) -> Flag {
  return document != 0 && ::standing.document == document;
}

auto PIXELS::VIEWS::SIZED::GET::frame() -> const Frame & {
  return ::standing.frame;
}

auto PIXELS::VIEWS::SIZED::GET::place() -> Place { return ::standing.place; }

auto PIXELS::VIEWS::SIZED::GET::whole(Whole document) -> Frame {
  return FRAME::whole(DOCUMENTS::GET::picture(document));
}
