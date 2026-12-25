// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/gui.hpp>

#include "raised/raised.hpp"

namespace PIXELS::VIEWS::SETTINGS {

constexpr STRING::Hot NAME = "settings";
constexpr RAISED::Control DOOR = {"pixels", "door.settings"};
constexpr Whole THEME = 0, CANVAS = 1, SHORTCUTS = 2;

struct Page {
  STRING::Hot name = "";
  Whole rank = THEME;
  STRING::Hot first = "";
  void (*stood)(GUI::Handle page) = nullptr;
  void (*turn)(GUI::Handle page) = nullptr;
  auto (*hear)(const KEYS::Chord &struck, Flag repeated)
    -> HEARING::Answer = nullptr;
};

auto offer(const Page &page) -> Flag;

void raise(Whole rank);

void lower();

namespace GET {

auto standing() -> Whole;

auto page() -> const Page &;

auto pages() -> const Vector<Page> &;

}  // namespace GET

}  // namespace PIXELS::VIEWS::SETTINGS
