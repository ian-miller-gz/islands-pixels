// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::SESSION::VALUES {

constexpr STRING::Hot FILE = "settings.yaml";

enum Whose { SETTING, USER, PICTURE };

struct Row {
  STRING::Hot key = "";
  String first;
  Whose whose = USER;
  auto (*get)(Whole document) -> String = nullptr;
  auto (*set)(Whole document, const String &value) -> Flag = nullptr;
};

auto offer(const Row &row) -> Flag;

void read();

void turn();

void close();

void first(const Vector<String> &keys);

namespace GET {

auto rows() -> const Vector<Row> &;

auto row(const String &key) -> const Row *;

auto settled() -> Flag;

auto written() -> Flag;

}  // namespace GET

}  // namespace PIXELS::SESSION::VALUES
