// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;

constexpr STRING::Hot IMAGE = "convert.image";

}  // namespace

void PIXELS::VIEWS::CONVERT::choose() {
  CHOOSER::raise(
    NAME,
    {.mode = CHOOSER::OPEN,
     .folder = SESSION::FOLDERS::standing(SESSION::FOLDERS::IMPORT)},
    {NAME, ::IMAGE});
}

void PIXELS::VIEWS::CONVERT::chosen() {
  if (GUI::GET::clicked(RAISED::GET::page(), ::IMAGE)) choose();
  String path;
  if (!CHOOSER::taken(NAME, path) || path.empty()) return;
  SESSION::FOLDERS::set(SESSION::FOLDERS::IMPORT, path);
  MAKER::open(path);
}
