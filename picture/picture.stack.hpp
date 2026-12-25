// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.edit.hpp"

namespace PIXELS::PICTURE::STACK {

constexpr Whole MOST = LAYERS;
constexpr Whole LETTERS = PALETTE::LETTERS;
constexpr Whole FULL = 100;

struct Change {
  Whole layer = 0;
  Facts facts;
};

auto named(const Picture &picture, const String &wanted) -> String;

auto typed(const String &text) -> String;

auto blank(const Picture &picture) -> Layer;

auto twin(const Picture &picture, Whole layer) -> Layer;

auto added(const Picture &picture, const Layer &layer) -> Edit;

auto removed(const Picture &picture, Whole layer) -> Edit;

auto moved(const Picture &picture, Whole layer, Whole row) -> Edit;

auto lent(const Picture &picture, Whole layer, Whole gap) -> Edit;

auto changed(const Picture &picture, const Vector<Change> &changes) -> Edit;

auto alone(const Picture &picture, Whole layer) -> Vector<Change>;

auto beside(const Picture &picture, Whole layer, Integer up) -> Whole;

auto row(const Picture &picture, Whole layer) -> Whole;

auto layer(const Picture &picture, Whole row) -> Whole;

auto kept(Whole percent) -> Channel;

auto percent(Channel opacity) -> Whole;

}  // namespace PIXELS::PICTURE::STACK
