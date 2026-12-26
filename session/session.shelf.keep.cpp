// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "session.shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using SHELF::Entry;
using SHELF::Kept;
using SHELF::Told;
namespace FORMS = PALETTE::FILING;

auto laid(Kept &kept, const String &file, const PALETTE::Palette &palette)
  -> Told {
  const String text = FORMS::written(palette, FORMS::GPL);
  if (const DISK::Answer refused = SHELF::lay(kept, file, text))
    return {.answer = SHELF::FAILED, .disk = refused, .palette = palette};
  std::erase_if(
    kept.entries, [&](const Entry &one) { return one.file == file; });
  kept.entries.push_back({file, FORMS::normal(palette)});
  SHELF::sort(kept);
  return {.palette = palette};
}

auto standing(const Kept &kept, const String &name) -> String {
  for (const auto &[file, palette] : kept.entries)
    if (palette.name == name) return file;
  return {};
}

}  // namespace

auto PIXELS::SESSION::SHELF::keep(
  Kept &kept, const PALETTE::Palette &palette, Way way) -> Told {
  PALETTE::Palette wanted = palette;
  const PALETTE::Palette normal = FORMS::normal(palette);
  if (normal.swatches.empty()) return {.answer = ALIEN, .palette = palette};
  if (std::ranges::contains(kept.entries, normal, &Entry::palette))
    return {.answer = SAME, .palette = palette};
  const String stands = ::standing(kept, normal.name);
  if (!stands.empty() && way == ASKING)
    return {.answer = STANDS, .palette = palette};
  if (!stands.empty() && way == REPLACING) return ::laid(kept, stands, wanted);
  if (way == BESIDE)
    wanted.name = PALETTE::NAMES::free(names(kept.entries), palette.name);
  return ::laid(kept, fresh(kept, wanted.name), wanted);
}
