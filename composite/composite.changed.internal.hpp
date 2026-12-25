// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

#include "composite.changed.hpp"

namespace PIXELS::COMPOSITE {

using Layers = std::span<const PICTURE::Layer>;

struct Middle {
  Layers before, after;
};

auto seen(const PICTURE::Layer &layer) -> Flag;

auto alike(const PICTURE::Layer &one, const PICTURE::Layer &other) -> Flag;

auto parted(const PICTURE::Picture &before, const PICTURE::Picture &after)
  -> Middle;

}  // namespace PIXELS::COMPOSITE
