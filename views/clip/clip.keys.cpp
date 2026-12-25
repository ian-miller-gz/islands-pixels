// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"
#include "clip.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using HEARING::Act;

constexpr STRING::Hot AREA = "Select";

template <void (*ACT)(Whole)>
auto acted() -> Flag {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  if (front != 0) ACT(front);
  return front != 0;
}

auto row(STRING::Hot act, Char letter, Flag shift = false) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(letter), .control = true, .shift = shift}};
}

const KEYS::Row GONE = {
  .area = ::AREA,
  .act = CLIP::DELETE,
  .chord = {.action = INPUT::KEYS::DELETE}};

const Flag filed =
  HEARING::offer(Act{::row(CLIP::CUT, 'X'), ::acted<CLIP::cut>, true}) &&
  HEARING::offer(Act{::row(CLIP::COPY, 'C'), ::acted<CLIP::copy>, true}) &&
  HEARING::offer(
    Act{::row(CLIP::VISIBLE, 'C', true), ::acted<CLIP::visible>, true}) &&
  HEARING::offer(Act{::row(CLIP::PASTE, 'V'), ::acted<CLIP::paste>, true}) &&
  HEARING::offer(Act{::GONE, ::acted<CLIP::clear>, true});

}  // namespace
