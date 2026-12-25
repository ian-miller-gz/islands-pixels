// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"
#include "clip.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot LIST = "picture";
constexpr Whole FIRST = 10, SECOND = 20, THIRD = 30, FOURTH = 40, FIFTH = 50;

template <void (*ACT)(Whole)>
void acted() {
  ACT(SESSION::DOCUMENTS::GET::front());
}

template <auto (*ABLE)(Whole)->Flag>
auto able() -> Flag {
  return ABLE(SESSION::DOCUMENTS::GET::front());
}

const Flag filed = MENU::offer(
                     {.menu = ::LIST,
                      .id = "clip.cut",
                      .rank = ::FIRST,
                      .act = ::acted<CLIP::cut>,
                      .able = ::able<CLIP::GET::clears>,
                      .key = CLIP::CUT}) &&
                   MENU::offer(
                     {.menu = ::LIST,
                      .id = "clip.copy",
                      .rank = ::SECOND,
                      .act = ::acted<CLIP::copy>,
                      .able = ::able<CLIP::GET::copies>,
                      .key = CLIP::COPY}) &&
                   MENU::offer(
                     {.menu = ::LIST,
                      .id = "clip.visible",
                      .rank = ::THIRD,
                      .act = ::acted<CLIP::visible>,
                      .able = ::able<CLIP::GET::copies>,
                      .key = CLIP::VISIBLE}) &&
                   MENU::offer(
                     {.menu = ::LIST,
                      .id = "clip.paste",
                      .rank = ::FOURTH,
                      .act = ::acted<CLIP::paste>,
                      .able = ::able<CLIP::GET::pastes>,
                      .key = CLIP::PASTE}) &&
                   MENU::offer(
                     {.menu = ::LIST,
                      .id = "clip.delete",
                      .rank = ::FIFTH,
                      .act = ::acted<CLIP::clear>,
                      .able = ::able<CLIP::GET::clears>,
                      .key = CLIP::DELETE});

}  // namespace
