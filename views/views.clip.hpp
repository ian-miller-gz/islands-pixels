// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../picture.hpp"

namespace PIXELS::VIEWS::CLIP {

void copy(Whole document);

void visible(Whole document);

void cut(Whole document);

void clear(Whole document);

void paste(Whole document);

namespace GET {

auto copies(Whole document) -> Flag;

auto clears(Whole document) -> Flag;

auto pastes(Whole document) -> Flag;

auto seat(Whole document) -> PICTURE::Cell;

auto working(Whole document) -> Flag;

}  // namespace GET

}  // namespace PIXELS::VIEWS::CLIP
