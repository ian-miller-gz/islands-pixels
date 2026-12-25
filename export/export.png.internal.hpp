// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "export.png.hpp"

namespace PIXELS::EXPORT::PNG {

void number(Vector<Byte> &bytes, Whole value);

void chunk(Work &work, STRING::Hot name, const Vector<Byte> &bytes);

void packed(Work &work, Flag last);

auto header(const Look &look) -> Vector<Byte>;

void colours(Work &work);

}  // namespace PIXELS::EXPORT::PNG
