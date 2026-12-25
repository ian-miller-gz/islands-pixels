// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>

#include "../../views.hpp"
#include "sized.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::FRAME::Frame;
using PICTURE::FRAME::Side;

constexpr STRING::Hot WIDTH = "sized.width", HEIGHT = "sized.height";
constexpr STRING::Hot LEFT = "sized.left", TOP = "sized.top";

auto placed(STRING::Hot id, Integer value, Whole side) -> NUMBER::Cell {
  const Integer far = Integer(NUMBER::reached(side, Whole(std::abs(value))));
  return {id, value, -far, far};
}

auto sided(STRING::Hot id, Whole value, Whole side) -> NUMBER::Cell {
  return {id, Integer(value), 1, Integer(NUMBER::reached(2 * side, value))};
}

}  // namespace

void PIXELS::VIEWS::SIZED::cells(GUI::Handle page) {
  const Frame now = GET::frame();
  const Integer wide = Integer(now.w), high = Integer(now.h);
  const Integer w = NUMBER::given(page, ::WIDTH, wide);
  const Integer h = NUMBER::given(page, ::HEIGHT, high);
  const Integer x = NUMBER::given(page, ::LEFT, now.x) - now.x;
  const Integer y = NUMBER::given(page, ::TOP, now.y) - now.y;
  if (w != wide || h != high) size(w, h);
  if (x != 0 || y != 0)
    stand(GET::document(), PICTURE::FRAME::pulled(GET::frame(), Side{}, x, y));
}

void PIXELS::VIEWS::SIZED::written(GUI::Handle page) {
  const Frame whole = GET::whole(GET::document()), now = GET::frame();
  NUMBER::write(page, ::sided(::WIDTH, now.w, whole.w));
  NUMBER::write(page, ::sided(::HEIGHT, now.h, whole.h));
  NUMBER::write(page, ::placed(::LEFT, now.x, whole.w));
  NUMBER::write(page, ::placed(::TOP, now.y, whole.h));
}
