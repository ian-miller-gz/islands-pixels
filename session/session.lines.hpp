// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <utility>

#include <common.hpp>

namespace PIXELS::SESSION {

struct Lines {
  Vector<std::pair<String, String>> rows;
  auto operator==(const Lines &) const -> Bool = default;
};

auto read(const Vector<Byte> &bytes) -> Lines;

auto bytes(const Lines &lines) -> Vector<Byte>;

auto value(const Lines &lines, const String &key) -> const String *;

auto merged(const Lines &disk, const Lines &ours, const Vector<String> &changed)
  -> Lines;

}  // namespace PIXELS::SESSION
