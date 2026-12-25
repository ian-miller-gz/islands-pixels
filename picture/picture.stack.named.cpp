// SPDX-License-Identifier: AGPL-3.0-or-later
#include "picture.stack.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
namespace NAMES = PALETTE::NAMES;

constexpr STRING::Hot FIRST = "Layer";

auto names(const Picture &picture) -> Vector<String> {
  Vector<String> names;
  for (const Layer &layer : picture.layers) names.push_back(layer.facts.name);
  return names;
}

}  // namespace

auto PIXELS::PICTURE::STACK::named(const Picture &picture, const String &wanted)
  -> String {
  return NAMES::free(::names(picture), wanted);
}

auto PIXELS::PICTURE::STACK::typed(const String &text) -> String {
  return NAMES::typed(text);
}

auto PIXELS::PICTURE::STACK::blank(const Picture &picture) -> Layer {
  return {
    picture.next,
    {.name = NAMES::next(::names(picture), ::FIRST)},
    {picture.size, nullptr}};
}

auto PIXELS::PICTURE::STACK::twin(const Picture &picture, Whole layer)
  -> Layer {
  Layer twin = PICTURE::layer(picture, layer);
  twin.number = picture.next;
  twin.facts.name = named(picture, twin.facts.name);
  twin.facts.locked = false;
  return twin;
}
