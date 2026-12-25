// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PIXELS::SESSION::EXPORT {

struct Last {
  String path;
  Whole scale = 1;
};

void write(Whole document, const String &path, Whole scale, Flag replace);

void halt(Whole document);

void last(Whole document, const Last &last);

namespace GET {

auto last(Whole document) -> Last;

auto working(Whole document) -> Flag;

auto done(Whole document) -> Float;

}  // namespace GET

}  // namespace PIXELS::SESSION::EXPORT
