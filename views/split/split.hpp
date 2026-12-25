// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/backend/passes.hpp>
#include <island/gui/gui.hpp>

#include "split.seat.hpp"

namespace PIXELS::VIEWS::SPLIT {

constexpr Whole UPPER = 0, LOWER = 1, REGIONS = 2;
constexpr Float SHARE = 0.4f;

struct View {
  STRING::Hot name = "";
  STRING::Hot title = "";
  STRING::Hot body = "";
  Whole rank = 0;
  void (*stood)(Whole region) = nullptr;
  void (*left)(Whole region) = nullptr;
  void (*turn)(Whole region) = nullptr;
  void (*lay)(Whole region, GFX::Pass &pass) = nullptr;
};

auto offer(const View &view) -> Flag;

struct Tab {
  Whole number = 0;
  String text;
};

struct Taker {
  void (*front)(Whole region, Whole number) = nullptr;
  void (*crossed)(Whole region, Whole number) = nullptr;
  void (*focused)(Whole region) = nullptr;
};

void hold(const Taker &taker);

void tabs(Whole region, const Vector<Tab> &tabs, Whole front);

void open(Flag on);

void share(Float share);

void widen();

void show(Whole region, STRING::Hot view, Flag focused = true);

void focus(Whole region);

void give(Float east);

namespace GET {

auto opened() -> Flag;

auto share() -> Float;

auto view(Whole region) -> STRING::Hot;

auto before(Whole region) -> STRING::Hot;

auto focus() -> Whole;

auto under() -> Whole;

auto page(Whole region) -> GUI::Handle;

auto body(Whole region) -> GFX::Viewport;

auto top() -> Float;

}  // namespace GET

}  // namespace PIXELS::VIEWS::SPLIT
