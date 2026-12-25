// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <common.hpp>

#include "../picture.hpp"

namespace PIXELS::VIEWS::SIZED {

using PICTURE::FRAME::Frame;
using PICTURE::FRAME::Place;

constexpr STRING::Hot NAME = "sized";

void stand(Whole document, const Frame &frame);
void size(Integer w, Integer h);
void place(Place place);
auto drop() -> Flag;

void apply();
auto withdraw() -> Flag;

namespace GET {
auto document() -> Whole;
auto stands(Whole document) -> Flag;
auto frame() -> const Frame &;
auto place() -> Place;
auto whole(Whole document) -> Frame;
auto working() -> Flag;
auto waited() -> Whole;
}  // namespace GET

}  // namespace PIXELS::VIEWS::SIZED
