// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <utility>

#include <common.hpp>

namespace PIXELS::TEXT {

constexpr STRING::Hot CATALOGUE = "pixels.text";
constexpr STRING::Hot HOLE = "{}";

auto open(STRING::Hot assets) -> Status;

auto load(const Vector<Byte> &bytes) -> Status;

auto get(const String &id) -> const String &;

auto stated(const String &id) -> Flag;

auto fill(const String &id, const Vector<String> &parts) -> String;

namespace GET {

auto rows() -> const Vector<std::pair<String, String>> &;

auto generation() -> Whole;

}  // namespace GET

}  // namespace PIXELS::TEXT
