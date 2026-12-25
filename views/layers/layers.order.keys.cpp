// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.order.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LAYERS::Way;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace NATIVE = INPUT::KEYS;

constexpr STRING::Hot AREA = "Layers";

template <Way WAY>
auto acted() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (front != 0) LAYERS::move(front, WAY);
  return front != 0;
}

auto paged(STRING::Hot act, NATIVE::Action action) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.action = action, .control = true},
    .repeats = true};
}

const Flag filed =
  HEARING::offer(
    HEARING::Act{
      ::paged(LAYERS::RISE, NATIVE::PRIOR), ::acted<LAYERS::UP>, true}) &&
  HEARING::offer(
    HEARING::Act{
      ::paged(LAYERS::SINK, NATIVE::NEXT), ::acted<LAYERS::DOWN>, true});

}  // namespace
