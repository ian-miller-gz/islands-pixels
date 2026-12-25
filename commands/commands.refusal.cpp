// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "commands.hpp"

using namespace PIXELS::PICTURE;
namespace DOCUMENTS = PIXELS::SESSION::DOCUMENTS;

auto PIXELS::COMMANDS::refusal(Whole document) -> String {
  if (document == 0) return "no picture";
  if (!DOCUMENTS::ready(document)) return "a piece is landing";
  if (DOCUMENTS::free(document)) return {};
  const Picture &picture = DOCUMENTS::GET::picture(document);
  const Bar bar = barred(picture, picture.aimed);
  return layer(picture, bar.layer).facts.name +
         (bar.hidden ? " hidden" : " locked");
}
