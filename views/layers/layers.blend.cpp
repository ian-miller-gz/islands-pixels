// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../session.hpp"
#include "../../text.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole BLENDS = PICTURE::LIGHTEN + 1;

Whole asked = 0;

void raised(Whole document) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const PICTURE::Blend now = PICTURE::layer(picture, picture.aimed).facts.blend;
  Vector<MENU::Item> items;
  for (Whole blend = 0; blend < ::BLENDS; ++blend)
    items.push_back(
      {.text = PIXELS::TEXT::get(std::format("blend.{}.row", blend)),
       .ticked = blend == now});
  ::asked = document;
  MENU::raise(LAYERS::BLEND, items, {LAYERS::PAGE, LAYERS::BLEND});
}

}  // namespace

void PIXELS::VIEWS::LAYERS::blends() {
  const Whole front = DOCUMENTS::GET::front();
  if (GUI::GET::clicked(GET::page(), BLEND) && front != 0) ::raised(front);
  const Whole taken = MENU::taken(BLEND);
  if (taken >= ::BLENDS || front != ::asked) return;
  static_cast<void>(change(
    front, DOCUMENTS::GET::picture(front).aimed,
    [taken](PICTURE::Facts &facts) { facts.blend = PICTURE::Blend(taken); }));
}
