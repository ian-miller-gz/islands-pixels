// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/backend/passes.hpp>
#include <island/gui/gui.hpp>

namespace PIXELS::VIEWS::FACE {

constexpr Whole BASE = 0, REGION = 5, LAYERS = 10, PALETTE = 20, TOOLS = 30;
constexpr Whole RAISED = 50, MENU = 60, QUESTION = 70, CHOOSER = 80;
constexpr Whole EDITING = 90;
constexpr Whole TOLD = 100;

struct Page {
  STRING::Hot name = "";
  STRING::Hot layout = "";
  Whole rank = BASE;
  auto (*place)() -> GFX::Viewport = nullptr;
  void (*under)(GFX::Pass &pass) = nullptr;
  STRING::Hot panel = "";
  auto (*seat)(STRING::Hot page) -> GFX::Viewport = nullptr;
};

struct Stay {
  STRING::Hot name = "";
  void (*left)() = nullptr;
  void (*stood)() = nullptr;
};

auto offer(const Page &page) -> Flag;

auto offer(const Stay &stay) -> Flag;

void give(STRING::Hot name, const Vector<Byte> &bytes);

void take(STRING::Hot name);

void dress(Flag dark);

void again();

namespace GET {

auto page(STRING::Hot name) -> GUI::Handle;

auto dark() -> Flag;

auto turns() -> Whole;

auto standing() -> Flag;

auto pages() -> const Vector<Page> &;

auto over() -> GUI::Handle;

auto lists(STRING::Hot name) -> Vector<String>;

}  // namespace GET

}  // namespace PIXELS::VIEWS::FACE
