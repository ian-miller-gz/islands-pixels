// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.internal.hpp"

namespace PIXELS::VIEWS::LAYERS {

constexpr STRING::Hot TWIN = "layers.duplicate", JOINS = "layers.merge";

constexpr STRING::Hot DUPLICATE = "Duplicate", MERGE = "Merge down";
constexpr STRING::Hot PASTE = "Paste as a layer";

void duplicate(Whole document);

void copy(Whole document);

void paste(Whole document);

void pasted(Whole document, PICTURE::Size size);

void merge(Whole document);

void flatten(Whole document);

}  // namespace PIXELS::VIEWS::LAYERS
