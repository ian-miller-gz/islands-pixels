// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace STACK = PICTURE::STACK;
namespace SURFACE = VIEWS::SURFACE;

constexpr STRING::Hot NAME = "layer.opacity";
constexpr STRING::Hot TOLD = "layer opacity <percent> [<frames>]";
constexpr Whole COUNT = 3, VALUE = 2, FRAMES = 3;

struct Fade {
  Whole document = 0, layer = 0, percent = 0, frames = 0;
};
Fade fade;

auto faded(const Fade &one, Whole percent) -> PICTURE::Edit {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(one.document);
  PICTURE::Facts facts = PICTURE::layer(picture, one.layer).facts;
  facts.opacity = STACK::kept(percent);
  return STACK::changed(picture, {{one.layer, std::move(facts)}});
}

void turned() {
  if (!DOCUMENTS::GET::stands(::fade.document)) return void(::fade = {});
  const auto &[document, layer, percent, frames] = ::fade;
  if (frames > 0 && DOCUMENTS::ready(document)) {
    const Whole now = (percent + frames) % (STACK::FULL + 1);
    SURFACE::fade(document, layer);
    static_cast<void>(SURFACE::show(
      document, ::NAME, ::faded(::fade, now).after, VIEWS::LAYERS::LIVE));
    return void(--::fade.frames);
  }
  if (DOCUMENTS::ready(document))
    static_cast<void>(DOCUMENTS::apply(document, ::faded(::fade, percent)));
  SURFACE::back(document, ::NAME);
  ::fade = {};
}

void begun(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::COUNT && said.size() != ::COUNT + 1)
    return COMMANDS::refused(session, ::TOLD);
  const Whole percent = STRING::number<Whole>(said[::VALUE], STACK::FULL + 1);
  if (percent > STACK::FULL) return COMMANDS::refused(session, ::TOLD);
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  if (!DOCUMENTS::ready(front) || *SURFACE::GET::trial(front) != '\0')
    return COMMANDS::refused(session, "the picture is not free");
  ::fade = {
    front, DOCUMENTS::GET::picture(front).aimed, percent,
    said.size() > ::COUNT ? STRING::number<Whole>(said[::FRAMES]) : 0};
  if (::fade.frames == 0) ::turned();
}

const Flag offered =
  COMMANDS::offer({"layer", "opacity", ::TOLD, ::begun}) &&
  VIEWS::offer(
    VIEWS::Turn{.name = ::NAME, .stage = VIEWS::TURN, .turn = ::turned});

}  // namespace
