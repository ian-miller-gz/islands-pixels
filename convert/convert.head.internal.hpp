// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>
#include <string_view>

#include "convert.head.hpp"

namespace PIXELS::CONVERT::HEAD {

struct Reader {
  std::string_view bytes;
  Flag large = false;

  [[nodiscard]] auto number(Whole at, Whole count) const
    -> std::optional<Whole>;

  [[nodiscard]] auto from(Whole at, Whole most = std::string_view::npos) const
    -> Reader;
};

auto jpeg(const Reader &file) -> Head;

auto tga(const Reader &file) -> Head;

}  // namespace PIXELS::CONVERT::HEAD
