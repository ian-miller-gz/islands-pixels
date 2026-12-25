// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace STACK = PICTURE::STACK;
namespace HOLD = LAYERS::HOLD;

struct Pull {
  Whole document = 0, layer = 0;
  Flag carried = false;
};
Pull pull;
Flag pressing = false;

void pulled(Whole document, Whole percent) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (::pull.document == 0)
    ::pull = {document, picture.aimed, HOLD::take(document)};
  if (!::pull.carried) return;
  PICTURE::Facts facts = PICTURE::layer(picture, ::pull.layer).facts;
  facts.opacity = STACK::kept(percent);
  HOLD::show({{::pull.layer, std::move(facts)}});
}

void typed(Whole document, Whole percent) {
  const Whole aimed = DOCUMENTS::GET::picture(document).aimed;
  static_cast<void>(
    LAYERS::change(document, aimed, [percent](PICTURE::Facts &facts) {
      facts.opacity = STACK::kept(percent);
    }));
}

void freed() {
  if (::pull.carried) HOLD::land();
  ::pull = {};
}

auto pressed(GUI::Handle page) -> Flag {
  for (const GUI::Event &event : GUI::GET::events(page))
    if (event.kind == GUI::Event::PRESSED)
      ::pressing = event.id == LAYERS::FADER;
  ::pressing = ::pressing && GUI::GET::held(page);
  return ::pressing;
}

void neared(GUI::Handle page, Whole front) {
  const Flag free = *SURFACE::GET::trial(front) == '\0';
  if (::pull.carried || (free && GUI::GET::hover(page) == LAYERS::FADER))
    SURFACE::fade(front, LAYERS::faded(LAYERS::shown()).number);
}

void left() {
  if (::pull.carried && ::pull.document != DOCUMENTS::GET::front())
    static_cast<void>(HOLD::drop());
  ::pull.carried = ::pull.carried && HOLD::stands();
}

}  // namespace

auto PIXELS::VIEWS::LAYERS::faded(const PICTURE::Picture &picture)
  -> const PICTURE::Layer & {
  return PICTURE::layer(
    picture, ::pull.carried ? ::pull.layer : aimed(picture));
}

void PIXELS::VIEWS::LAYERS::opacity() {
  const GUI::Handle page = GET::page();
  const Whole front = DOCUMENTS::GET::front();
  ::left();
  ::neared(page, front);
  const Integer now = Integer(STACK::percent(faded(shown()).facts.opacity));
  const Whole given = Whole(
    std::clamp(
      NUMBER::given(page, OPACITY, now), Integer{0}, Integer(STACK::FULL)));
  const Flag changed = front != 0 && Integer(given) != now;
  if (::pressed(page)) {
    if (changed) ::pulled(front, given);
  } else if (::pull.document != 0) {
    ::freed();
  } else if (changed) {
    ::typed(front, given);
  }
  if (GUI::GET::committed(page, OPACITY)) GUI::edit(page, "");
}
