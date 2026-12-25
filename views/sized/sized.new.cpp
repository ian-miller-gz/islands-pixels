// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <utility>

#include "../../session.hpp"
#include "../../views.hpp"
#include "sized.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::MOST;

constexpr STRING::Hot WIDTH = "new.width", HEIGHT = "new.height";
constexpr STRING::Hot GROUND = "new.ground", CREATE = "new.create";
constexpr STRING::Hot TICK = "✓";
constexpr Whole FARTHEST = 256;
constexpr Float HALF = 0.5f;

constexpr Whole READY[] = {16, 32, 64, 128, 256};

struct Wanted {
  PICTURE::Size size = SESSION::BLANK::GET::size();
  Flag grounded = false;
};
auto wanted() -> Wanted & {
  static Wanted last;
  return last;
}

auto given(GUI::Handle page, STRING::Hot id, Whole side) -> Whole {
  return Whole(
    std::clamp<Integer>(
      NUMBER::given(page, id, Integer(side)), 1, Integer(MOST)));
}

void fill(GUI::Handle page, STRING::Hot id, Whole side) {
  NUMBER::write(
    page, {id, Integer(side), 1, Integer(NUMBER::reached(::FARTHEST, side))});
}

void grounded(GUI::Handle page) {
  if (GUI::GET::dialled(page, ::GROUND))
    ::wanted().grounded = GUI::GET::value(page, ::GROUND) > ::HALF;
  GUI::set(page, ::GROUND, GUI::Value{::wanted().grounded ? 1.0f : 0.0f});
  GUI::set(page, ::GROUND, GUI::Text{::wanted().grounded ? ::TICK : ""});
}

void created() {
  PICTURE::Picture picture = PICTURE::create(::wanted().size);
  if (::wanted().grounded)
    picture.layers[0].tiles =
      PICTURE::filled(picture.size, SESSION::COLOURS::GET::first());
  SESSION::BLANK::size(::wanted().size);
  RAISED::lower();
  static_cast<void>(SESSION::DOCUMENTS::open(std::move(picture), {}));
}

void turned() {
  const GUI::Handle page = RAISED::GET::page();
  auto &[w, h] = ::wanted().size;
  w = ::given(page, ::WIDTH, w);
  h = ::given(page, ::HEIGHT, h);
  for (const Whole side : ::READY)
    if (GUI::GET::clicked(page, std::format("new.{}", side).c_str()))
      w = h = side;
  ::fill(page, ::WIDTH, w);
  ::fill(page, ::HEIGHT, h);
  ::grounded(page);
  if (GUI::GET::clicked(page, ::CREATE)) ::created();
}

void opened() {
  NUMBER::type(RAISED::GET::page(), ::WIDTH, Integer(::wanted().size.w));
}

const Flag filed = RAISED::offer(
  {.name = SIZED::NEW,
   .panel = "new.window",
   .title = "new.title",
   .first = ::WIDTH,
   .call = ::CREATE,
   .opened = ::opened,
   .turn = ::turned});

}  // namespace
