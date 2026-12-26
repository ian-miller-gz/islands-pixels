// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.folders.hpp"

#include <array>
#include <filesystem>

#include "session.file.hpp"
#include "session.places.hpp"
#include "session.values.held.hpp"
#include "session.values.write.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
using Path = std::filesystem::path;

std::array<String, FOLDERS::IMPORT + 1> kept;

auto stands(const Path &folder) -> Flag {
  DISK::Stand stand;
  return DISK::stand(folder.string(), stand) == DISK::DONE && stand.folder;
}

template <FOLDERS::Use USE>
auto row(STRING::Hot key) -> VALUES::Row {
  return {
    .key = key,
    .get = [](Whole) { return ::kept[USE]; },
    .set =
      [](Whole, const String &folder) {
        ::kept[USE] = folder;
        return true;
      }};
}

const Flag filed = VALUES::offer(::row<FOLDERS::OPEN>("folder.open")) &&
                   VALUES::offer(::row<FOLDERS::SAVE>("folder.save")) &&
                   VALUES::offer(::row<FOLDERS::EXPORT>("folder.export")) &&
                   VALUES::offer(::row<FOLDERS::IMPORT>("folder.import"));

}  // namespace

auto PIXELS::SESSION::FOLDERS::get(Use use) -> String {
  Path folder = ::kept[use];
  while (folder.has_relative_path() && !::stands(folder))
    folder = folder.parent_path();
  return folder.has_relative_path() ? folder.string() : FILING::GET::folder();
}

auto PIXELS::SESSION::FOLDERS::standing(Use use) -> String {
  const String folder = get(use);
  return ::stands(folder) ? folder : PLACES::GET::home();
}

void PIXELS::SESSION::FOLDERS::set(Use use, const String &path) {
  const Path whole = std::filesystem::absolute(path).lexically_normal();
  const String folder = whole.parent_path().string();
  if (VALUES::lasting(folder)) ::kept[use] = folder;
}
