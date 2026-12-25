// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.shape.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::TOOLS::SHAPE;
using PICTURE::Window;
using Figure = auto (*)(PICTURE::Cell, PICTURE::Size, const Window &)
  -> Vector<PICTURE::Run>;

struct Range {
  Integer from = 0, to = 0;
};

auto spans(Figure figure, const Box &box, const Range &range) -> Vector<Span> {
  Vector<Span> spans(Whole(range.to - range.from));
  const Window window{{box.x, range.from}, {box.x + Integer(box.w), range.to}};
  for (const auto &[from, wide] :
       figure({box.x, box.y}, {box.w, box.h}, window))
    spans[Whole(from.y - range.from)] = {from.x, from.x + Integer(wide)};
  return spans;
}

auto both(const Span &one, const Span &other) -> Span {
  return {std::max(one.from, other.from), std::min(one.to, other.to)};
}

auto inner(const Vector<Span> &rows, Whole at) -> Span {
  const auto &[from, to] = rows[at];
  return ::both(::both({from + 1, to - 1}, rows[at - 1]), rows[at + 1]);
}

auto less(const Box &box, Whole size) -> Box {
  if (2 * size >= std::min(box.w, box.h)) return {box.x, box.y, 0, 0};
  const Integer by = Integer(size);
  return {box.x + by, box.y + by, box.w - 2 * size, box.h - 2 * size};
}

auto drawn(Figure figure, const Box &box, const Pen &pen, PICTURE::Size size)
  -> PICTURE::Mask {
  const Range seen{
    std::max<Integer>(box.y, 0),
    std::min(box.y + Integer(box.h), Integer(size.h))};
  if (seen.from >= seen.to) return {size, {}};
  const Range wider{seen.from - 1, seen.to + 1};
  const Vector<Span> whole = ::spans(figure, box, wider);
  const Flag thick = pen.size > 1;
  const Vector<Span> rest =
    thick ? ::spans(figure, ::less(box, pen.size), wider) : whole;
  Vector<Band> bands;
  for (Whole at = 1; at + 1 < whole.size(); ++at)
    bands.push_back(
      {whole[at], pen.filled ? Span{} : ::both(::inner(whole, at), rest[at])});
  return masked(bands, seen.from, size);
}

}  // namespace

auto PIXELS::TOOLS::SHAPE::mask(const Rectangle &rectangle, PICTURE::Size size)
  -> PICTURE::Mask {
  return ::drawn(PICTURE::rectangle, rectangle.box, rectangle.pen, size);
}

auto PIXELS::TOOLS::SHAPE::mask(const Ellipse &ellipse, PICTURE::Size size)
  -> PICTURE::Mask {
  return ::drawn(PICTURE::ellipse, ellipse.box, ellipse.pen, size);
}
