// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/input.hpp>

namespace PIXELS::KEYS {

struct Chord {
  INPUT::KEYS::Action action = INPUT::KEYS::TEXT;
  Whole code = 0;
  Flag control = false, shift = false, alt = false;
  auto operator==(const Chord &) const -> Bool = default;
};

struct Row {
  STRING::Hot area = "", act = "";
  Chord chord;
  Flag repeats = false;
  Flag shared = false;
  STRING::Hot held = "";
  STRING::Hot view = "";
};

using Naming = auto (*)(const String &name) -> String;

auto spelled(const Row &row, Naming naming = nullptr) -> String;

auto spelled(const Vector<Row> &rows, Naming naming = nullptr) -> String;

auto id(const Row &row) -> String;

auto alike(const Row &one, const Row &other) -> Flag;

auto listed(Vector<Row> rows, const Vector<String> &order) -> Vector<Row>;

auto clashes(const Vector<Row> &rows) -> Vector<Row>;

auto plain(const Chord &chord) -> Flag;

struct Board {
  Flag pressed = false, held = false;
};

auto repeated(const Chord &chord, const Board &board) -> Flag;

auto acts(const Row &row, Flag repeated) -> Flag;

auto folded(const Chord &chord) -> Chord;

auto met(const Row &row, const Chord &struck) -> Flag;

}  // namespace PIXELS::KEYS
