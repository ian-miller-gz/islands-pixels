// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.hpp"

namespace PIXELS::VIEWS::LAYERS {

constexpr STRING::Hot OPACITY = "layers.opacity", BLEND = "layers.blend";
constexpr STRING::Hot FADER = "layers.opacity.bar";
constexpr STRING::Hot ADD = "layers.add", FIELD = "layers.name";

namespace HOLD {

auto take(Whole document) -> Flag;

void show(const Vector<PICTURE::STACK::Change> &changes);

void land();

auto drop() -> Flag;

void lay();

auto stands() -> Flag;

}  // namespace HOLD

void settle();

auto waits() -> Flag;

void naming();

auto named() -> Whole;

void presses();

auto taken(const Press &press) -> const Taker *;

void clicked(const Press &press);

auto spent() -> Flag;

struct Part {
  Whole place = NONE;
  Cell cell = NOWHERE;
};
auto part(GUI::Handle page, const String &id) -> Part;

auto pressed(GUI::Handle page, const String &id) -> Press;

auto drop() -> Flag;

void opacity();

auto faded(const PICTURE::Picture &picture) -> const PICTURE::Layer &;

void blends(), menus(), adds(), copies();

void head(GUI::Handle page, Whole document, const PICTURE::Picture &picture);
void rows();

void follow(GUI::Handle page, const PICTURE::Picture &picture);

auto alone(Whole document, const PICTURE::Picture &picture, Whole layer)
  -> Vector<PICTURE::STACK::Change>;

void thumbs();
void thumbed(GFX::Pass &pass);

auto shown() -> const PICTURE::Picture &;

auto aimed(const PICTURE::Picture &picture) -> Whole;

}  // namespace PIXELS::VIEWS::LAYERS
