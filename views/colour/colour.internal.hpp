// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"

namespace PIXELS::VIEWS::COLOUR {

struct Part {
  void (*read)(GUI::Handle page) = nullptr;
  void (*write)(GUI::Handle page) = nullptr;
};

auto square() -> Part;
auto strips() -> Part;
auto cells() -> Part;
auto hex() -> Part;
auto name() -> Part;

void read(GUI::Handle page);

auto typed(GUI::Handle page, STRING::Hot id) -> Flag;

void note(GUI::Handle page);

void forsake();

void hold(GUI::Handle page);

auto drop() -> Flag;

auto deaf() -> Flag;

struct Spot {
  Float across = 0.0f, down = 0.0f;
  Flag pulled = false;
};

auto spot(GUI::Handle page, STRING::Hot board) -> Spot;

void mark(
  GUI::Handle page, STRING::Hot board, STRING::Hot mark, const Spot &spot);

auto heard(const KEYS::Chord &struck, Flag repeated) -> HEARING::Answer;

auto leaving(RAISED::Leaving how) -> Flag;

auto within(GUI::Position at) -> Flag;

}  // namespace PIXELS::VIEWS::COLOUR
