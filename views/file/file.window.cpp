// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "file.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using Path = std::filesystem::path;
namespace KEPT = SESSION::FILE;
namespace FOLDERS = SESSION::FOLDERS;

constexpr STRING::Hot OPEN = "file.open", SAVE = "file.save";
constexpr Char BETWEEN = '/', INSTEAD = '-';

Whole named = 0;

auto written(Whole document) -> String {
  String name = KEPT::GET::name(document);
  std::ranges::replace(name, ::BETWEEN, ::INSTEAD);
  return name;
}

void raised(Whole document, const String &folder, const String &name) {
  ::named = document;
  CHOOSER::raise(
    ::SAVE,
    {.mode = CHOOSER::SAVE,
     .folder = folder,
     .name = name,
     .ending = KEPT::ENDING},
    FILE::DOOR);
}

void saved(const String &path) {
  if (path.empty()) return LEAVING::stay();
  if (!SESSION::DOCUMENTS::GET::stands(::named)) return;
  const Flag bare = Path(path).filename().empty();
  const String whole =
    KEPT::ended(bare ? path + ::written(::named) : path, KEPT::ENDING);
  DISK::Stand stand;
  const Flag own = whole == KEPT::GET::path(::named) &&
                   DISK::stand(whole, stand) == DISK::DONE;
  if (own) return FILE::over(::named, whole);
  KEPT::save(::named, whole, false);
}

}  // namespace

void PIXELS::VIEWS::FILE::open() {
  CHOOSER::raise(
    ::OPEN, {.mode = CHOOSER::OPEN, .folder = FOLDERS::standing(FOLDERS::OPEN)},
    DOOR);
}

void PIXELS::VIEWS::FILE::save(Whole document) {
  const String path = KEPT::GET::path(document);
  if (path.empty()) return ask(document);
  KEPT::save(document, path, false);
}

void PIXELS::VIEWS::FILE::ask(Whole document) {
  const String own = KEPT::GET::path(document);
  const String from = own.empty() ? KEPT::GET::image(document) : own;
  ::raised(
    document,
    from.empty() ? FOLDERS::get(FOLDERS::SAVE)
                 : Path(from).parent_path().string(),
    ::written(document));
}

void PIXELS::VIEWS::FILE::ask(Whole document, const String &path) {
  ::raised(document, Path(path).parent_path().string(), FILES::named(path));
}

void PIXELS::VIEWS::FILE::chosen() {
  String path;
  if (CHOOSER::taken(::OPEN, path) && !path.empty()) KEPT::open(path);
  if (CHOOSER::taken(::SAVE, path)) ::saved(path);
}
