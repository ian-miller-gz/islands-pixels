// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.reduce.hpp"

namespace PIXELS::CONVERT::REDUCE {

constexpr PICTURE::Channel HARD = 128;

auto shares(Whole source, Whole made) -> Vector<Span>;

auto blocks(Whole source, Whole by) -> Vector<Span>;

auto share(const Span &span, Whole place) -> Whole;

auto total(const Span &span) -> Whole;

auto merged(const Raster &raster, Whole by) -> Raster;

auto edged(PICTURE::Colour colour, Flag soft) -> PICTURE::Colour;

auto mean(const Sum &sum, PICTURE::Channel alpha) -> PICTURE::Colour;

auto finished(const Pass &pass) -> Flag;

void average(Work &work, Pass &pass, Flag soft);

void averaged(Work &work);
void detailed(Work &work);
void picked(Work &work);

}  // namespace PIXELS::CONVERT::REDUCE
