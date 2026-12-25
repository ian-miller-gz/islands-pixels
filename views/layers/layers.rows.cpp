// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/tip.hpp>

#include "../../session.hpp"
#include "layers.lit.hpp"
#include "layers.order.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Layer;

constexpr STRING::Hot ON = "layer.on", OFF = "layer.off", LIT = "layer.lit";
constexpr STRING::Hot NAMED = "layer.name", HIDDEN = "layer.hidden";
constexpr STRING::Hot CARRIED = "layer.carried";
constexpr Float SIZE = 14.0f, WIDE = 112.0f, DOWN = 5.0f;

void marked(
  GUI::Handle page, const String &id, STRING::Hot mark, Flag on, Flag lit) {
  const String ink = id + ".mark";
  GUI::set(page, id.c_str(), GUI::Style{lit ? LIT : "entry"});
  GUI::set(page, ink.c_str(), GUI::Style{on ? ::ON : ::OFF});
  GUI::set(page, ink.c_str(), GUI::Image{mark});
}

auto dressed(const Layer &layer) -> STRING::Hot {
  if (LAYERS::lifted(layer.number)) return ::CARRIED;
  return layer.facts.shown ? ::NAMED : ::HIDDEN;
}

void named(GUI::Handle page, const String &row, const Layer &layer) {
  const auto &[number, facts, tiles] = layer;
  const String id = row + ".name";
  const String shown = ROOM::cut(facts.name, ::SIZE, ::WIDE);
  const Flag under = number == LAYERS::named();
  GUI::set(page, id.c_str(), GUI::Style{::dressed(layer)});
  GUI::set(page, id.c_str(), GUI::Text{under ? String() : shown});
  GUI::TIP::note(page, row.c_str(), shown == facts.name ? "" : facts.name);
}

void written(
  GUI::Handle page, const String &row, const PICTURE::Picture &picture,
  const Layer &layer) {
  const LAYERS::Lit &lit = LAYERS::lit();
  const auto &[number, facts, tiles] = layer;
  const Flag here = lit.left > 0.0f && lit.layer == number &&
                    lit.document == SESSION::DOCUMENTS::GET::front();
  ::marked(
    page, row + ".eye", facts.shown ? "mark.eye" : "mark.shut", facts.shown,
    here && !lit.lock);
  ::marked(
    page, row + ".lock", facts.locked ? "mark.lock" : "mark.open", facts.locked,
    here && lit.lock);
  ::named(page, row, layer);
  const String aimed = row + ".aimed", cross = row + ".cross";
  GUI::set(
    page, aimed.c_str(), GUI::Visibility{number == LAYERS::aimed(picture)});
  GUI::set(page, cross.c_str(), GUI::Visibility{picture.layers.size() > 1});
}

void typed(GUI::Handle page, const PICTURE::Picture &picture, Float step) {
  if (LAYERS::named() == 0) return;
  const Whole row = PICTURE::STACK::row(picture, LAYERS::named());
  const Whole first = GUI::GET::first(page, LAYERS::LIST);
  GUI::Position at = GUI::GET::position(page, LAYERS::FIELD);
  at.y = (Float(row) - Float(first)) * step + ::DOWN;
  GUI::set(page, LAYERS::FIELD, at);
}

}  // namespace

void PIXELS::VIEWS::LAYERS::rows() {
  const GUI::Handle page = GET::page();
  const Whole document = SESSION::DOCUMENTS::GET::front();
  const PICTURE::Picture &picture = shown();
  const Whole count = document == 0 ? 0 : picture.layers.size();
  head(page, document, picture);
  GUI::set(page, LIST, GUI::Rows{count});
  if (count > 0) follow(page, picture);
  const Whole first = GUI::GET::first(page, LIST);
  const Whole window = GUI::GET::window(page, LIST);
  for (Whole place = 0; place < window && first + place < count; ++place)
    ::written(
      page, GET::seat(place), picture,
      picture.layers[count - 1 - first - place]);
  ::typed(
    page, picture, GUI::GET::pitch(page, LIST) + GUI::GET::pad(page, LIST));
}
