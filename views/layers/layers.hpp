// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../../picture.hpp"
#include "../../views.hpp"

namespace PIXELS::VIEWS::LAYERS {

constexpr STRING::Hot PAGE = "layers", LIST = "layers.rows";
constexpr STRING::Hot NAME = "layers";
constexpr STRING::Hot ROW = "layer";

enum Cell { EYE, LOCK, THUMB, TITLE, CROSS, NOWHERE };

struct Press {
  Whole document = 0, layer = 0;
  Cell cell = NOWHERE;
  GUI::Position from, at;
  Flag opened = false, closed = false;
  Flag travelled = false;
  Flag control = false, shift = false, alt = false;
};

struct Taker {
  STRING::Hot name = "";
  auto (*wants)(const Press &press) -> Flag = nullptr;
  void (*turn)(const Press &press) = nullptr;
  void (*drop)() = nullptr;
};

auto offer(const Taker &taker) -> Flag;

using Act = std::function<void()>;

auto act(Whole document, const Act &act) -> Flag;

using Maker = std::function<PICTURE::Edit(const PICTURE::Picture &picture)>;

auto edit(Whole document, const Maker &maker) -> Flag;

auto change(
  Whole document, Whole layer,
  const std::function<void(PICTURE::Facts &facts)> &change) -> Flag;

void aim(Whole document, Whole layer);

void add(Whole document);

void remove(Whole document, Whole layer);

void rename(Whole document, Whole layer);

void light(Whole document, Whole layer, Flag lock);

void reveal(Whole document, Whole layer);

namespace GET {

auto page() -> GUI::Handle;

auto taker() -> STRING::Hot;

auto row(Float y) -> Whole;

auto seat(Whole place) -> String;

}  // namespace GET

}  // namespace PIXELS::VIEWS::LAYERS
