// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.face.hpp"

namespace PIXELS::VIEWS::FACE {

constexpr Whole MOST = Whole{1} << 20;

struct Sheet {
  Page page;
  GUI::Handle handle = GUI::NONE;
  String source;
  Flag filed = true;
  Flag given = false;
  Vector<Byte> bytes;
  Flag shown = false;
  GFX::Viewport place = {};
};

auto sheets() -> Vector<Sheet> &;

auto sheet(STRING::Hot name) -> Sheet *;

auto stays() -> const Vector<Stay> &;

auto open(STRING::Hot assets) -> Status;

void wear();

void load(Sheet &sheet);

void stand();

void renew();

void turn();

void leave();

void place();

void draw(GFX::Pass &pass);

void close();

namespace GET {

auto wanted() -> Flag;

auto open() -> GUI::Handle;

auto raised() -> GUI::Handle;

}  // namespace GET

}  // namespace PIXELS::VIEWS::FACE
