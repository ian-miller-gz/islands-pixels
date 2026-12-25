// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <string_view>

#include "../../session.hpp"
#include "marquee.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using MARQUEE::Act;
using MARQUEE::act;
using PICTURE::Mask;
using PICTURE::Size;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace SELECT = MARQUEE::SELECT;

constexpr Whole DRAWN = 105;

auto boxed(const Act &now, Size size) -> Mask {
  const SELECT::Box box = MARQUEE::extent(now);
  return std::string_view(now.tool) == MARQUEE::ELLIPSE
           ? SELECT::ellipse(box, size)
           : SELECT::rectangle(box, size);
}

void outlined(Act &now) {
  if (!MARQUEE::meant(now)) return ANTS::hide(now.document, ANTS::HAND);
  if (now.join == SELECT::NEW) SELECTION::cover(now.document);
  if (!now.stale) return;
  const Size size = DOCUMENTS::GET::picture(now.document).size;
  Mask mask = MARQUEE::boxed(now.tool) ? ::boxed(now, size)
                                       : SELECT::traced(now.path, size);
  ANTS::show(
    now.document, ANTS::HAND, std::make_shared<const Mask>(std::move(mask)));
  now.stale = false;
}

auto joined(Act &now) -> Flag {
  const Whole document = now.document;
  if (!MARQUEE::meant(now)) {
    if (!now.landed) SELECTION::none(document);
    return true;
  }
  const Size size = DOCUMENTS::GET::picture(document).size;
  if (MARQUEE::boxed(now.tool)) {
    SELECTION::take(document, ::boxed(now, size), now.join);
    return true;
  }
  if (now.made && now.made->size != size) now.made = nullptr;
  if (!now.made) MARQUEE::enclose(now);
  if (!now.made) return false;
  SELECTION::take(document, *now.made, now.join);
  return true;
}

void turned() {
  Act &now = act();
  if (now.document == 0) return;
  ::outlined(now);
  if (now.opened && !now.released) return;
  now.opened = !now.work && SELECTION::vacant(now.document);
  if (!now.opened || !now.released || !::joined(now)) return;
  static_cast<void>(MARQUEE::drop());
}

const Flag filed = VIEWS::offer(
  Turn{.name = "marquee", .stage = TURN, .rank = ::DRAWN, .turn = ::turned});

}  // namespace

auto PIXELS::VIEWS::MARQUEE::meant(const Act &act) -> Flag {
  if (act.dragged || act.landed) return act.dragged;
  return act.join != SELECT::NEW || (boxed(act.tool) && act.rule.fixed);
}

auto PIXELS::VIEWS::MARQUEE::extent(const Act &act) -> SELECT::Box {
  return boxed(act.tool) ? SELECT::box(act.from, act.to, act.rule)
                         : SELECT::box(act.path);
}
