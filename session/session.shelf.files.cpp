// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "session.shelf.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
namespace FORMS = PALETTE::FILING;
using Path = std::filesystem::path;

constexpr STRING::Hot HEX = ".hex", GPL = ".gpl";

auto formed(const String &path) -> FORMS::Form {
  const String ending = Path(path).extension().string();
  return PALETTE::NAMES::folded(ending) == ::HEX ? FORMS::HEX : FORMS::GPL;
}

}  // namespace

auto PIXELS::SESSION::SHELF::fetch(Kept &kept, const String &path) -> Told {
  Vector<Byte> bytes;
  const DISK::Answer found = DISK::read(path, bytes, FORMS::LARGEST);
  if (found == DISK::LARGE) return {.answer = ALIEN};
  if (found != DISK::DONE) return {.answer = FAILED, .disk = DISK::UNREADABLE};
  const FORMS::Read read = FORMS::read(bytes, Path(path).stem().string());
  if (read.form == FORMS::NEITHER) return {.answer = ALIEN};
  Told told = {.answer = SAME, .palette = read.palette};
  if (!kept.folder.empty()) told = keep(kept, read.palette, BESIDE);
  told.passed = read.passed;
  told.left = read.left;
  return told;
}

auto PIXELS::SESSION::SHELF::write(
  const String &path, const PALETTE::Palette &palette, Flag replace) -> Told {
  const Flag bare = Path(path).extension().empty();
  const String own = DISK::followed(bare ? path + ::GPL : path);
  DISK::Stand stand;
  const Flag stands = DISK::stand(own, stand) == DISK::DONE;
  if (stands && stand.folder)
    return {.answer = FAILED, .disk = DISK::UNWRITABLE};
  if (stands && !replace) return {.answer = STANDS};
  const String text = FORMS::written(palette, ::formed(path));
  const DISK::Answer answer = DISK::replace(own, bytes(text), true);
  if (answer != DISK::DONE) return {.answer = FAILED, .disk = answer};
  return {};
}
