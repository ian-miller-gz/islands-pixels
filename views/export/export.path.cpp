// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "export.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using Path = std::filesystem::path;
namespace KEPT = SESSION::FILING;

constexpr STRING::Hot FOLDER = "export.folder", CELL = "export.name";

auto brief(const String &folder) -> String {
  const Path path(folder);
  return (path.parent_path().filename() / path.filename()).string();
}

void placed(const Path &path) {
  EXPORT::standing().folder = path.parent_path().string();
  if (path.has_stem()) EXPORT::standing().name = path.stem().string();
}

}  // namespace

auto PIXELS::VIEWS::EXPORT::begun(Whole document) -> Standing {
  const SESSION::EXPORT::Last last = SESSION::EXPORT::GET::last(document);
  Standing begun{
    document, SESSION::FOLDERS::get(SESSION::FOLDERS::EXPORT),
    KEPT::GET::name(document), last.scale};
  for (const String &path :
       {last.path, KEPT::GET::path(document), KEPT::GET::image(document)}) {
    if (path.empty()) continue;
    begun.folder = Path(path).parent_path().string();
    begun.name = Path(path).stem().string();
    break;
  }
  return begun;
}

void PIXELS::VIEWS::EXPORT::path(GUI::Handle page) {
  auto &[document, folder, name, scale] = standing();
  if (GUI::GET::committed(page, ::CELL))
    name = STRING::trim(String(GUI::GET::text(page, ::CELL)));
  if (name.empty()) name = KEPT::GET::name(document);
  if (!GUI::GET::seated(page) || GUI::GET::editing(page) != ::CELL)
    GUI::set(page, ::CELL, GUI::Text{name});
  GUI::set(page, ::FOLDER, GUI::Text{::brief(folder)});
  if (GUI::GET::clicked(page, ::FOLDER))
    CHOOSER::raise(
      NAME,
      {.mode = CHOOSER::SAVE,
       .folder = folder,
       .name = name,
       .ending = KEPT::PNG},
      {NAME, ::FOLDER});
}

void PIXELS::VIEWS::EXPORT::chosen() {
  String path;
  if (CHOOSER::taken(NAME, path) && !path.empty() && stands()) ::placed(path);
}
