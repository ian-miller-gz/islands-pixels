// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "session.lines.hpp"
#include "session.values.hpp"

namespace PIXELS::SESSION::KEPT {

constexpr Whole PICTURES = 100;
constexpr Float PERIOD = 1.0f;

void read();

void turn(const Vector<Whole> &shown);

void finish();

auto arrived() -> Vector<Whole>;

auto give(Whole document) -> Flag;

auto pruned(const Lines &lines, Whole most) -> Lines;

namespace GET {

auto written() -> Flag;

auto pictures() -> Whole;

}  // namespace GET

}  // namespace PIXELS::SESSION::KEPT
